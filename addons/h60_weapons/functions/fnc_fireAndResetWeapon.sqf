#include "script_component.hpp"
/**
 * Used to fire a weapon that is currently not selected, and then reset the selected weapon
 * Weapon "MISSILE" fires the first missile carried. "ROCKET" fires the unguided rocket type
 * selected or, with another weapon selected, the first type carried that has rounds left.
 */

IS_EITHER_PILOT;
IS_MASTER_ARM;

params ["_vehicle","_weapon","_fireMode"];

// The pilot's weapon, muzzle and fire mode before the shot. selectWeapon alone would put the
// weapon back on its first fire mode (the rocket pod's is a hidden AI mode, shown as "DAR").
(weaponState [_vehicle, [-1]]) params ["_currentWeapon", "_currentMuzzle", "_currentMode"];
if (_weapon == "ROCKET") then {
	private _rockets = (_vehicle weaponsTurret [-1]) select {_x isKindOf ["hct_hydra", configFile >> "CfgWeapons"]};
	_weapon = if (_currentWeapon in _rockets) then {_currentWeapon} else {
		_rockets param [_rockets findIf {_vehicle ammo _x > 0}, ""]
	};
};
if (_weapon == "") exitWith {};
// "MISSILE" is checked in fnc_commandFireMissile, once it is known which missile that is
if (_weapon != "MISSILE" && {!([_vehicle, _weapon] call hct_h60_weapons_fnc_canFire)}) exitWith {};
if (_weapon == "MISSILE") then {
	[_vehicle] call hct_h60_weapons_fnc_commandFireMissile;
} else {
	driver _vehicle forceWeaponFire [_weapon,_fireMode];
};

if (_currentWeapon != "") then {
	_vehicle selectWeaponTurret [_currentWeapon, [-1], _currentMuzzle, _currentMode];
};
