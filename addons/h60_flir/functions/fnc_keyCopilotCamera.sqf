#include "..\script_component.hpp"
/*
 * Author: Ampersand
 * Toggle the copilot's fullscreen FLIR (the scripted camera). The "FLIR Copilot Camera"
 * user action calls this; it was a CBA keybind until every pack keybind moved to the
 * game's own controls menu (CfgUserActions).
 *
 * Arguments:
 * None
 *
 * Return Value:
 * False when it did nothing <BOOLEAN>
 *
 * Example:
 * call hct_h60_flir_fnc_keyCopilotCamera
 *
 * Public: No
 */

IS_EITHER_PILOT;
if (
  hct_h60_flir_isVisibleMap ||
  {!hct_h60_flir_controllable} ||
  {!hct_h60_flir_playerIsCopilot} ||
  {hct_h60_flir_featureCamera != ""}
) exitWith {false};

hct_h60_flir_isInScriptedCamera = !hct_h60_flir_isInScriptedCamera;
[hct_h60_flir_isInScriptedCamera] call hct_h60_flir_fnc_scriptedCamera;
true
