#include "script_component.hpp"
/*
 * Author: Ampersand
 * Handle the Fire Selected Weapon event.
 * Run PFH to fire the weapon until the key is released, the pilot leaves the seat, or another
 * weapon is selected.
 *
 * Arguments:
 * 0: Is Key Down <BOOLEAN>
 * 1: Vehicle <OBJECT>
 * 2: Pilot holding the key <OBJECT> (default: the one in the pilot seat)
 *
 * Return Value:
 * None
 *
 * Example:
 * [true] call hct_h60_weapons_fnc_ehFireSelected
 */

params ["_isKeyDown", "_vehicle", ["_unit", objNull]];
if (isNull _unit) then {_unit = driver _vehicle};

hct_h60_weapons_isKeyUp = !_isKeyDown;

if (hct_h60_weapons_isKeyUp) exitWith {};

private _currentWeapon = currentWeapon _vehicle;
if !([_vehicle, _currentWeapon] call hct_h60_weapons_fnc_canFire) exitWith {};
// Guns, and any fire mode set to automatic fire (the rocket pod's Ripple), keep firing while
// the key is held. Everything else fires once per press.
(weaponState [_vehicle, [-1]]) params ["", "", ["_currentMode", ""]];
private _isAutomatic = getNumber (configFile >> "CfgWeapons" >> _currentWeapon >> _currentMode >> "autoFire") == 1;
if !(
  _isAutomatic ||
  {_currentWeapon isKindOf ["MGunCore", configFile >> "CfgWeapons"]} ||
  {_currentWeapon isKindOf ["CannonCore", configFile >> "CfgWeapons"]}
) exitWith {
  _vehicle fireAtTarget [objNull];
};

if (!isNil "hct_h60_weapons_fireSelectedPFH") exitWith {};

// Every frame on purpose: fireAtTarget only fires once the weapon is ready, so
// polling each frame keeps the full rate of fire. (This read a non-existent
// "_reloadTime" property, which is 0 - i.e. every frame. A real reloadTime delay
// would add up to a frame per shot, ~15% fewer rounds on the M230.) Runs only
// while the trigger is held.
private _reloadTime = 0;
hct_h60_weapons_fireSelectedPFH = [{
    params ["_args", "_pfhID"];
    _args params ["_vehicle", "_currentWeapon", "_unit"];

    if (
      hct_h60_weapons_isKeyUp ||
      {!alive _vehicle} ||
      {!alive _unit} ||
      {_unit != driver _vehicle && {(_vehicle unitTurret _unit) isNotEqualTo [0]}} || // left the seat
      {currentWeapon _vehicle != _currentWeapon} || // fires what is selected, so not on into the next
      {!([_vehicle, _currentWeapon] call hct_h60_weapons_fnc_canFire)} // made safe while firing
    ) exitWith {
        [_pfhID] call CBA_fnc_removePerFrameHandler;
        hct_h60_weapons_fireSelectedPFH = nil;
    };

    _vehicle fireAtTarget [objNull];
}, _reloadTime, [_vehicle, _currentWeapon, _unit]] call CBA_fnc_addPerFrameHandler;
