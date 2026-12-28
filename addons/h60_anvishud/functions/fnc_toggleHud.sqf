#include "\z\vtx\addons\uh60_anvishud\script_component.hpp"
/*
 * hct_h60_anvishud_fnc_toggleHud
 *
 * Turns your HMD on or off. It comes on in the units set in the addon options.
 *
 * params ["_value"] - above 0 is on, anything else is off
 */

params ["_value"];

private _mode = [-1, hct_h60_anvishud_settingUnits] select (_value > 0);
vehicle player setUserMFDValue [USERMFDV_ANVISHUDMODE, _mode];

[vehicle player] call hct_h60_anvishud_fnc_configureHMD;
