#include "script_component.hpp"
/*
 * hct_h60_flir_fnc_slewToPoint
 *
 * Points the EOS at the flight plan's active waypoint or at the map mark and holds it there
 * (EOS POINT CONTROL page, MFD Slew To Waypoint). Does nothing when there is no such point.
 *
 * State, on the vehicle and shared with everyone - "hct_h60_flir_pointMode":
 *   [0] MAN, a pilot steers it: the default, and what any other pointing puts it back to
 *       (fnc_syncPilotCamera)
 *   [1 FPLN / 2 ACTIVE TGT, player who chose it, position AGL]
 * The player's own machine follows the point when it changes (fnc_perSecond), as both kinds
 * of point are theirs.
 *
 * params [(object) vehicle, (string) "FPLN" or "TGT"]
 */

params ["_vehicle", "_source"];

if (!hct_h60_flir_controllable) exitWith {};
if (_vehicle getVariable ["hct_h60_flir_stowed", true]) exitWith {};
if (call hct_h60_flir_otherPilotHasControl) exitWith {};

private _position = [_source] call hct_h60_fms_fnc_getNavPoint;
if (_position isEqualTo []) exitWith {};

private _target = AGLToASL _position;
_vehicle setPilotCameraTarget _target;
[[], _target, objNull, true] call hct_h60_flir_fnc_syncPilotCamera;

// after the sync, which puts the mode back to MAN
_vehicle setVariable ["hct_h60_flir_pointMode", [[1, 2] select (_source == "TGT"), player, _position], true];
