#include "..\script_component.hpp"
/*
 * Author: Perk
 * Handle the Fire Laser (designator) key, toggle or hold.
 *
 * Arguments:
 * 0: State <NUMBER> (optional, default -1)
 *    -1: toggle, 0: force off, 1: force on
 *
 * Return Value:
 * None
 *
 * Example:
 * [] call hct_h60_weapons_fnc_keyLaserDesignator
 * [1] call hct_h60_weapons_fnc_keyLaserDesignator
 */

params [["_state", -1]];

IS_EITHER_PILOT;

private _isOn = isLaserOn hct_vehicle;
private _turnOn = if (_state == -1) then { !_isOn } else { _state == 1 };

if (_turnOn isEqualTo _isOn) exitWith {};
// switching off always goes through
if (_turnOn && {!([hct_vehicle, "Laserdesignator_pilotCamera"] call hct_h60_weapons_fnc_canFire)}) exitWith {};

// Weapon, muzzle and fire mode to go back to: selectWeapon alone resets the fire mode.
private _weaponState = weaponState [hct_vehicle, [-1]];
driver hct_vehicle forceWeaponFire ["Laserdesignator_pilotCamera", "Laserdesignator_pilotCamera"];

[{
  params ["_vehicle", "_weaponState"];
  if (isNull _vehicle) exitWith {};
  _weaponState params ["_weapon", "_muzzle", "_mode"];
  if (_weapon == "") exitWith {};
  _vehicle selectWeaponTurret [_weapon, [-1], _muzzle, _mode];
}, [hct_vehicle, _weaponState]] call CBA_fnc_execNextFrame;
