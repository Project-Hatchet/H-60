#include "..\script_component.hpp"
/*
 * Author: Hatchet
 * Toggle Help Mode (the cockpit label overlay). The "Help Mode" user action calls this
 * on key release; it was a CBA keybind until every pack keybind moved to the game's own
 * controls menu (CfgUserActions).
 *
 * Arguments:
 * None
 *
 * Return Value:
 * None
 *
 * Example:
 * call hct_h60_ui_fnc_keyHelp
 *
 * Public: No
 */

private _vehicle = vehicle player;
if !([_vehicle, "ui", QBASE_CLASS] call hct_core_fnc_hasModule) exitWith {};

hct_h60_ui_helpEnabled = !hct_h60_ui_helpEnabled;
[_vehicle, hct_h60_ui_helpEnabled] call hct_h60_ui_fnc_showHelp;
