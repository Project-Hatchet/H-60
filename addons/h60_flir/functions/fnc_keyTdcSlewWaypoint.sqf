#include "script_component.hpp"
/*
 * Author: Perk
 * Slew FLIR to the active point (map mark, or else the waypoint) same as the FLIR page's
 * "Slew To Waypoint" button.
 *
 * Arguments:
 * NONE
 *
 * Return Value:
 * None
 *
 * Example:
 * call hct_h60_flir_fnc_keyTdcSlewWaypoint
 */

IS_EITHER_PILOT;

// the point the nav displays show: the map mark if there is one, or else the waypoint
private _source = ["FPLN", "TGT"] select ((["TGT"] call hct_h60_fms_fnc_getNavPoint) isNotEqualTo []);
[hct_vehicle, _source] call hct_h60_flir_fnc_slewToPoint;
