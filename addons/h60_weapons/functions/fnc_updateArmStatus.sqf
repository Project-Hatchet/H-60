#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_updateArmStatus
 *
 * Works out what the FMS WEAPONS pages and the MFD show for each weapon: 0 NOT INST, 1 SAFE,
 * 2 ARM; which weapon the pilot has selected, the WOW override and the rocket fire mode. Also tells the pilots when Master Arm changes.
 *
 * params [(object) vehicle]
 */

params ["_vehicle"];

private _masterSafe = _vehicle getVariable ["hct_h60_weapons_masterArm_isSafe", true];
private _safed = _vehicle getVariable ["hct_h60_weapons_safed", []];
private _pilotWeapons = _vehicle weaponsTurret [-1];

private _stores = (getPylonMagazines _vehicle) apply {
	if (_x == "") then {""} else {
		(getText (configFile >> "CfgMagazines" >> _x >> "pylonWeapon")) call hct_h60_weapons_fnc_getWeaponKey
	}
};
private _hasFixedMinis = "hct_MH60M_M134_minigun" in _pilotWeapons;

private _fnc_state = {
	params ["_key", "_installed"];
	if (!_installed) exitWith {0};
	[2, 1] select (_masterSafe || {_key in _safed})
};
// A door gun shows its gunner's own power switch
private _fnc_doorGun = {
	params ["_turret", "_side"];
	private _hasGun = (_vehicle weaponsTurret _turret) findIf {_x isKindOf ["hct_wpn_m134", configFile >> "CfgWeapons"]} != -1;
	if (!_hasGun || {_vehicle animationPhase format ["Minigun_%1_hide", _side] > 0.5}) exitWith {0};
	[1, 2] select (_vehicle animationPhase format ["Switch_minigun_safe_%1", toLowerANSI _side] > 0.5)
};

private _miniL = if (_hasFixedMinis) then {["MINI", true] call _fnc_state} else {[[1], "L"] call _fnc_doorGun};
private _miniR = if (_hasFixedMinis) then {["MINI", true] call _fnc_state} else {[[2], "R"] call _fnc_doorGun};
private _selected = 1 + (["ROCKETS", "GUN", "HELLFIRE", "MINI"] find ((_vehicle currentWeaponTurret [-1]) call hct_h60_weapons_fnc_getWeaponKey));

// The game's own fire mode key changes the mode as well: the page follows it
if (local _vehicle) then {
	(weaponState [_vehicle, [-1]]) params [["_weapon", ""], "", ["_mode", ""]];
	if (
		_weapon isKindOf ["hct_hydra", configFile >> "CfgWeapons"]
		&& {_mode in ["Single", "Burst"]}
		&& {_mode != (_vehicle getVariable ["hct_h60_weapons_rocketMode", "Single"])}
	) then {
		_vehicle setVariable ["hct_h60_weapons_rocketMode", _mode, true];
	};
};
private _isRipple = (_vehicle getVariable ["hct_h60_weapons_rocketMode", "Single"]) == "Burst";

private _values = getUserMFDValue _vehicle;
{
	_x params ["_index", "_value"];
	if ((_values param [_index, -1]) != _value) then {
		_vehicle setUserMFDValue [_index, _value];
	};
} forEach [
	[USERMFDV_WPN_ROCKETS, ["ROCKETS", "ROCKETS" in _stores] call _fnc_state],
	[USERMFDV_WPN_GUN, ["GUN", "GUN" in _stores] call _fnc_state],
	[USERMFDV_WPN_HELLFIRE, ["HELLFIRE", "HELLFIRE" in _stores] call _fnc_state],
	[USERMFDV_WPN_MINIL, _miniL],
	[USERMFDV_WPN_MINIR, _miniR],
	[USERMFDV_WPN_MASTER, [2, 1] select _masterSafe],
	[USERMFDV_WPN_SELECTED, _selected],
	[USERMFDV_WPN_WOWOVRD, parseNumber (_vehicle getVariable ["hct_h60_weapons_wowOverride", false])],
	[USERMFDV_WPN_RKTMODE, parseNumber _isRipple]
];

// Either pilot can switch Master Arm, so both are told
private _shown = missionNamespace getVariable ["hct_h60_weapons_shownMasterArm", []];
if (_shown isNotEqualTo [_vehicle, _masterSafe]) then {
	hct_h60_weapons_shownMasterArm = [_vehicle, _masterSafe];
	if ((_shown param [0, objNull]) isEqualTo _vehicle) then {
		private _text = ["STR_ace_safemode_TookOffSafety", "STR_ace_safemode_PutOnSafety"] select _masterSafe;
		[localize _text, getText (configOf _vehicle >> "picture")] call ace_common_fnc_displayTextPicture;
	};
};
