/*
 * hct_h60_weapons_fnc_toggleArm
 *
 * SAFE / ARM key of a weapon's FMS page. Master Arm arms every weapon, so this only does
 * something while Master Arm is on. The DAP's two miniguns are one weapon and switch together;
 * a door gunner's minigun belongs to the gunner's own switch and is left alone.
 *
 * params [(object) vehicle, (string) key from fnc_getWeaponKey]
 */

params ["_vehicle", "_key"];

if (_vehicle getVariable ["hct_h60_weapons_masterArm_isSafe", true]) exitWith {};
if (_key == "MINI" && {!("hct_MH60M_M134_minigun" in (_vehicle weaponsTurret [-1]))}) exitWith {};

private _safed = +(_vehicle getVariable ["hct_h60_weapons_safed", []]);
if (_key in _safed) then {
	_safed = _safed - [_key];
} else {
	_safed pushBack _key;
};
_vehicle setVariable ["hct_h60_weapons_safed", _safed, true];

[_vehicle] call hct_h60_weapons_fnc_updateArmStatus;
