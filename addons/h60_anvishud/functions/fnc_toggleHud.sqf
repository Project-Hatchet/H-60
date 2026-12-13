#include "\z\vtx\addons\uh60_anvishud\script_component.hpp"
/*
 * hct_h60_anvishud_fnc_toggleHud
 *
 * Toggles your HMD
 *
 * params ["_value"]
 */

params ["_value"];

vehicle player setUserMFDValue [USERMFDV_ANVISHUDMODE, _value];

[vehicle player] call hct_h60_anvishud_fnc_configureHMD;
