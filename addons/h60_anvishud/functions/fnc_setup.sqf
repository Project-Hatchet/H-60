#include "\z\vtx\addons\uh60_anvishud\script_component.hpp"
/*
 * hct_h60_anvishud_fnc_setup
 *
 * initial setup of ANVIS/HUD-24T
 *
 * params (array)[(object) vehicle]
 */

params ["_vehicle"];

_vehicle setUserMFDValue [USERMFDV_ANVISHUDMODE, hct_h60_anvishud_defaultMode];

[_vehicle] call hct_h60_anvishud_fnc_configureHMD;

true
