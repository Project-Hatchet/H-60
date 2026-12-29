#include "script_component.hpp"
/*
 * Author: Ampersand
 * Handle the Next Weapon event.
 * S
 *
 * Arguments:
 * 0: Vehicle <OBJECT>
 *
 * Return Value:
 * None
 *
 * Example:
 * [_vehicle] call hct_h60_weapons_fnc_ehNextWeapon
 */

params ["_vehicle"];


private _currentWeapon = currentWeapon _vehicle;

private _weapons = weapons _vehicle - ["CMFlareLauncher", "hct_wpn_flareLauncher", "hct_wpn_chaffLauncher", "Laserdesignator_pilotCamera"];
if (_weapons isEqualTo []) exitWith {};
private _currentWeaponIndex = _weapons find _currentWeapon;
private _nextWeaponIndex = _currentWeaponIndex + 1;
if (_nextWeaponIndex == count _weapons) then {
    _nextWeaponIndex = 0;
};

_vehicle selectWeapon (_weapons select _nextWeaponIndex);
