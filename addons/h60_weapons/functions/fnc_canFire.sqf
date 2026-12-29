/*
 * hct_h60_weapons_fnc_canFire
 *
 * Whether the pilots' arming lets a weapon fire: Master Arm is on and the weapon has not been
 * made safe on its FMS page. The laser and the flares are not held by it.
 * The door gunners' miniguns have their own switches and never come through here.
 *
 * State, on the vehicle and shared with everyone:
 *   hct_h60_weapons_masterArm_isSafe (bool, unset = safe)
 *   hct_h60_weapons_safed (array of keys from fnc_getWeaponKey made safe since Master Arm went on)
 *
 * params [(object) vehicle, (string) weapon class]
 */

params ["_vehicle", ["_weapon", ""]];

if (toLowerANSI _weapon in ["", "laserdesignator_pilotcamera", "cmflarelauncher"]) exitWith {true};
if (_vehicle getVariable ["hct_h60_weapons_masterArm_isSafe", true]) exitWith {false};

!((_weapon call hct_h60_weapons_fnc_getWeaponKey) in (_vehicle getVariable ["hct_h60_weapons_safed", []]))
