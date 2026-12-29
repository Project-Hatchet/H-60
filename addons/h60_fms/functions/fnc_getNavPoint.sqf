/*
 * hct_h60_fms_fnc_getNavPoint
 *
 * A point this player can navigate or point the FLIR to. Both are the player's own: the
 * waypoints are their group's, and a map mark (Shift + left click) is only theirs.
 *
 * params [(string) "FPLN" the waypoint selected on the FMS, "TGT" the map mark, "ACTIVE" the one
 *         the nav displays use: the map mark, or else the waypoint]
 * returns (array) position AGL, [] when there is none
 */

params ["_source"];

if (_source != "FPLN" && {customWaypointPosition isNotEqualTo []}) exitWith {
  [customWaypointPosition # 0, customWaypointPosition # 1, 0]
};
if (_source == "TGT") exitWith {[]};

private _group = group player;
private _index = missionNamespace getVariable ["hct_h60_fms_wpSelection", currentWaypoint _group];
if (_index < 0 || {_index >= count waypoints _group}) exitWith {[]};

// a group with no waypoints still has Arma's own first one, at [0,0,0]
private _position = waypointPosition [_group, _index];
[_position, []] select ((_position select [0, 2]) isEqualTo [0, 0])
