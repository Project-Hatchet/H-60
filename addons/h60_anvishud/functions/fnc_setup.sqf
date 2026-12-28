#include "\z\vtx\addons\uh60_anvishud\script_component.hpp"
/*
 * hct_h60_anvishud_fnc_setup
 *
 * initial setup of ANVIS/HUD-24T
 *
 * params (array)[(object) vehicle]
 */

params ["_vehicle"];

private _mode = [-1, hct_h60_anvishud_settingUnits] select (hct_h60_anvishud_defaultMode > 0);
_vehicle setUserMFDValue [USERMFDV_ANVISHUDMODE, _mode];

[_vehicle] call hct_h60_anvishud_fnc_configureHMD;

true
