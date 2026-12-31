#include "script_component.hpp"
#include "\z\vtx\addons\uh60_fms\config\fmsDefines.hpp"
/*
 * hct_h60_weapons_fnc_ehWas
 *
 * Works the weapon action switch where the aircraft is local.
 *   LEFT, RIGHT  select what that pylon carries. The side already selected goes back to nothing
 *                selected (hct_wpn_was).
 *   FORE, AFT    the next or previous rocket type on the selected pylon, passing over types that
 *                have run out. Nothing else has types to step through.
 *   NONE         nothing selected.
 *
 * It goes by the weapon selected at that moment, so the game's weapon group keys can be
 * used alongside. hct_h60_weapons_wasSide (0 left, 1 right, -1 none) only settles which
 * pylon is meant when both carry the same weapon. A station handed to the copilot's turret is not
 * the pilot's to select, and is passed over.
 *
 * params [(object) vehicle, (string) input]
 */

params ["_vehicle", "_input"];

private _pilotWeapons = _vehicle weaponsTurret [-1];
if (!alive _vehicle || {!("hct_wpn_was" in _pilotWeapons)}) exitWith {};

private _pylons = getPylonMagazines _vehicle;
private _current = _vehicle currentWeaponTurret [-1];
private _side = _vehicle getVariable ["hct_h60_weapons_wasSide", -1];

// The weapons on a pylon: [those with rounds left, all of them]. Its slots are every other one,
// the store or rocket zone A first.
private _fnc_carried = {
	params ["_side"];
	private _loaded = [];
	private _all = [];
	{
		if (_x == "" || {_forEachIndex % 2 != _side}) then {continue};
		private _weapon = getText (configFile >> "CfgMagazines" >> _x >> "pylonWeapon");
		if !(_weapon in _pilotWeapons) then {continue};
		_all pushBackUnique _weapon;
		if ((_vehicle ammoOnPylon (_forEachIndex + 1)) > 0) then {_loaded pushBackUnique _weapon};
	} forEach _pylons;
	[_loaded, _all]
};

private _fnc_select = {
	params ["_weapon"];
	// Without a mode the game takes the weapon's first, which for rockets is one meant for AI.
	// Rockets take the mode chosen on the FMS ROCKETS page, if the weapon has it (APKWS does not).
	private _cfg = configFile >> "CfgWeapons" >> _weapon;
	private _modes = (getArray (_cfg >> "modes")) select {_x != "this" && {getNumber (_cfg >> _x >> "showToPlayer") == 1}};
	private _mode = _vehicle getVariable ["hct_h60_weapons_rocketMode", "Single"];
	if !(_mode in _modes) then {_mode = _modes param [0, ""]};
	if (_mode == "") then {
		_vehicle selectWeaponTurret [_weapon, [-1]];
	} else {
		_vehicle selectWeaponTurret [_weapon, [-1], _weapon, _mode];
	};
};

private _selected = "";
switch (_input) do {
	case "NONE": {
		_side = -1;
		_selected = "hct_wpn_was";
	};
	case "LEFT";
	case "RIGHT": {
		private _newSide = parseNumber (_input == "RIGHT");
		([_newSide] call _fnc_carried) params ["_loaded", "_all"];
		if (_all isEqualTo []) exitWith {};
		if (_side == _newSide && {_current in _all}) exitWith {
			_side = -1;
			_selected = "hct_wpn_was";
		};
		_side = _newSide;
		// Already on this pylon's weapon through another key: keep it, and the rocket type with it
		_selected = if (_current in _loaded) then {_current} else {(_loaded + _all) select 0};
		// With the same weapon on both pylons, the selected one is to fire first
		private _cfgPylons = configOf _vehicle >> "Components" >> "TransportPylonsComponent" >> "Pylons";
		private _priorities = ("true" configClasses _cfgPylons) apply {getNumber (_x >> "priority")};
		{
			if (_forEachIndex % 2 == _side) then {_priorities set [_forEachIndex, _x + 10]};
		} forEach +_priorities;
		_vehicle setPylonsPriority _priorities;
	};
	case "FORE";
	case "AFT": {
		if ((_current call hct_h60_weapons_fnc_getWeaponKey) != "ROCKETS") exitWith {};
		// Rockets picked with another key: the pylon that has them
		if (_side < 0 || {!(_current in (([_side] call _fnc_carried) select 1))}) then {
			_side = [0, 1] findIf {_current in (([_x] call _fnc_carried) select 1)};
		};
		if (_side < 0) exitWith {};
		([_side] call _fnc_carried) params ["_loaded", "_all"];
		private _types = _all select {
			(_x == _current || {_x in _loaded}) && {(_x call hct_h60_weapons_fnc_getWeaponKey) == "ROCKETS"}
		};
		private _count = count _types;
		if (_count < 2) exitWith {};
		private _step = [_count - 1, 1] select (_input == "FORE");
		_selected = _types select (((_types find _current) + _step) mod _count);
	};
};
if (_selected == "") exitWith {};

_vehicle setVariable ["hct_h60_weapons_wasSide", _side, true];
[_selected] call _fnc_select;
[_vehicle] call hct_h60_weapons_fnc_updateArmStatus;

// An FMS already on a weapons page follows the switch; one on any other page is left alone
private _page = switch (_selected call hct_h60_weapons_fnc_getWeaponKey) do {
	case "ROCKETS": {FMS_PAGE_WPN_ROCKETS};
	case "GUN": {FMS_PAGE_WPN_GUN};
	case "HELLFIRE": {FMS_PAGE_WPN_HELLFIRE};
	default {-1};
};
if (_page < 0) exitWith {};
private _values = getUserMFDValue _vehicle;
{
	private _shown = _values param [_x, -1];
	if (_shown != _page && {_shown in [
		FMS_PAGE_WPN, FMS_PAGE_WPN_ROCKETS, FMS_PAGE_WPN_GUN, FMS_PAGE_WPN_HELLFIRE, FMS_PAGE_WPN_MINIL, FMS_PAGE_WPN_MINIR
	]}) then {
		[_vehicle, [_x, _page], true] call hct_h60_fms_fnc_interaction_pageChange;
	};
} forEach [FMS_L_PAGE_INDEX, FMS_R_PAGE_INDEX];
