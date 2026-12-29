#include "script_component.hpp"
/*
 * Author: Ampersand
 * Handle the Master Arm key. Switching to ARM arms every weapon; one can then be made safe on
 * its FMS page (fnc_toggleArm).
 *
 * Arguments:
 * 0: Is Key Down <BOOLEAN>
 *
 * Return Value:
 * None
 *
 * Example:
 * [true] call hct_h60_weapons_fnc_keyMasterArm
 */

IS_EITHER_PILOT; // Sets _unit and _vehicle

private _isSafe = hct_vehicle getVariable ["hct_h60_weapons_masterArm_isSafe", true];
if (_isSafe) then {
  hct_vehicle setVariable ["hct_h60_weapons_safed", [], true];
};
hct_vehicle setVariable ["hct_h60_weapons_masterArm_isSafe", !_isSafe, true];

[hct_vehicle] call hct_h60_weapons_fnc_updateArmStatus;
