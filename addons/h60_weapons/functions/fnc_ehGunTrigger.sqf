#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_ehGunTrigger
 *
 * Fires a gun for as long as either pilot holds its trigger, without changing the weapon
 * selected. Each pilot's trigger counts by itself, so one letting go does not stop the other.
 * A pilot who leaves the seat has let go. Arming is checked on every shot (fnc_canFire).
 *
 * params [(object) vehicle, (string) "GUN" | "MINI", (bool) trigger is down, (object) pilot]
 */

params ["_vehicle", "_key", "_isDown", "_unit"];

if (isNil {_vehicle getVariable QGVAR(triggers)}) then {
	_vehicle setVariable [QGVAR(triggers), createHashMap];
};
private _triggers = _vehicle getVariable QGVAR(triggers);
private _isFiring = _key in _triggers;
private _holders = (_triggers getOrDefault [_key, []]) - [_unit];

if (!_isDown) exitWith {
	if (_isFiring) then {_triggers set [_key, _holders]}; // the handler ends itself
};

private _weapons = _vehicle weaponsTurret [-1];
private _weapon = _weapons param [_weapons findIf {(_x call hct_h60_weapons_fnc_getWeaponKey) == _key}, ""];
if (_weapon == "" || {!([_vehicle, _weapon] call hct_h60_weapons_fnc_canFire)}) exitWith {};

_holders pushBack _unit;
_triggers set [_key, _holders];
if (_isFiring) exitWith {};

// Every frame, as for Fire Selected Weapon: the gun only fires once it is ready
[{
	params ["_args", "_pfhID"];
	_args params ["_vehicle", "_key", "_weapon", "_triggers"];

	private _isHeld = (_triggers getOrDefault [_key, []]) findIf {
		alive _x && {_x == driver _vehicle || {(_vehicle unitTurret _x) isEqualTo [0]}}
	} != -1;
	if (
		!_isHeld ||
		{!alive _vehicle} ||
		{!local _vehicle} ||
		{!([_vehicle, _weapon] call hct_h60_weapons_fnc_canFire)} // made safe while firing
	) exitWith {
		[_pfhID] call CBA_fnc_removePerFrameHandler;
		_triggers deleteAt _key;
	};

	_vehicle fireAtTarget [objNull, _weapon];
}, 0, [_vehicle, _key, _weapon, _triggers]] call CBA_fnc_addPerFrameHandler;
