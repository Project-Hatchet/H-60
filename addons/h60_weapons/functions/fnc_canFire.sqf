/*
 * hct_h60_weapons_fnc_canFire
 *
 * Whether the pilots' arming lets a weapon fire: Master Arm is on and the weapon has not been
 * made safe on its FMS page. The laser has its own arm and on / off switches, on the FMS's
 * LASER CONTROL page. Flares and chaff have
 * theirs too, on the CMWS CONTROL page: fnc_cmFired holds them.
 * The door gunners' miniguns have their own switches and never come through here.
 *
 * State, on the vehicle and shared with everyone:
 *   hct_h60_weapons_masterArm_isSafe (bool, unset = safe)
 *   hct_h60_weapons_laser_isSafe (bool, unset = safe)
 *   hct_h60_weapons_laser_isOn (bool, unset = on) - LRF/D on: the laser fires when commanded
 *   hct_h60_weapons_safed (array of keys from fnc_getWeaponKey made safe since Master Arm went on)
 *
 * params [(object) vehicle, (string) weapon class]
 */

params ["_vehicle", ["_weapon", ""]];

if (toLowerANSI _weapon in ["", "cmflarelauncher", "hct_wpn_flarelauncher", "hct_wpn_chafflauncher"]) exitWith {true};
if (_weapon == "Laserdesignator_pilotCamera") exitWith {
	!(_vehicle getVariable ["hct_h60_weapons_laser_isSafe", true])
	&& {_vehicle getVariable ["hct_h60_weapons_laser_isOn", true]}
};
if (_vehicle getVariable ["hct_h60_weapons_masterArm_isSafe", true]) exitWith {false};

!((_weapon call hct_h60_weapons_fnc_getWeaponKey) in (_vehicle getVariable ["hct_h60_weapons_safed", []]))
