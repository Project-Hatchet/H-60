#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_setDesignator
 *
 * Sets the laser designator's two codes and which one is in use, for the whole crew.
 * Without the optional arguments it applies what is already set (a pilot getting in).
 *
 * State, on the vehicle and shared with everyone:
 *   hct_h60_weapons_dsgCodes ([DSG1, DSG2], indexes into hct_h60_weapons_laserCodes)
 *   hct_h60_weapons_dsgActive (0 DSG1, 1 DSG2)
 * USERMFDV_LRFD, the code letter the MFD draws, follows it on each machine: here at once, on
 * the other crew's in h60_flir fnc_updateEosText.
 *
 * params [(object) vehicle, (array) codes (optional), (number) active (optional)]
 */

params ["_vehicle", ["_codes", []], ["_active", -1]];

if (_codes isEqualTo []) then {
	_codes = _vehicle getVariable ["hct_h60_weapons_dsgCodes", [0, 1]];
} else {
	_vehicle setVariable ["hct_h60_weapons_dsgCodes", _codes, true];
};
if (_active == -1) then {
	_active = _vehicle getVariable ["hct_h60_weapons_dsgActive", 0];
} else {
	_vehicle setVariable ["hct_h60_weapons_dsgActive", _active, true];
};

_vehicle setUserMFDValue [USERMFDV_LRFD, _codes # _active];

private _laserCode = [_vehicle, "LRFD"] call hct_h60_weapons_fnc_getLaserCode;
if ((_vehicle getVariable ["ace_laser_code", -1]) != _laserCode) then {
	_vehicle setVariable ["ace_laser_code", _laserCode, true];
};
