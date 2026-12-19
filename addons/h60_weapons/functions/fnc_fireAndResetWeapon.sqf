#include "script_component.hpp"
/**
 * Used to fire a weapon that is currently not selected, and then reset the selected weapon
 */

IS_EITHER_PILOT;
IS_MASTER_ARM;

params ["_vehicle","_weapon","_fireMode"];

// The pilot's weapon, muzzle and fire mode before the shot. selectWeapon alone would put the
// weapon back on its first fire mode (the rocket pod's is a hidden AI mode, shown as "DAR").
(weaponState [_vehicle, [-1]]) params ["_currentWeapon", "_currentMuzzle", "_currentMode"];
if (_weapon == "MISSILE") then {
	[_vehicle] call hct_h60_weapons_fnc_commandFireMissile;
} else {
	driver _vehicle forceWeaponFire [_weapon,_fireMode];
};

if (_currentWeapon != "") then {
	_vehicle selectWeaponTurret [_currentWeapon, [-1], _currentMuzzle, _currentMode];
};
