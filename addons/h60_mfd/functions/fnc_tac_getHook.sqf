#include "script_component.hpp"
/*
 * hct_h60_mfd_fnc_tac_getHook
 *
 * TAC page: hooks the sensor target or waypoint nearest the cursor and shows its info.
 *
 * params [(object) vehicle]
 */

_getHookableObjects = {
	private _hookableObjects = getSensorTargets vehicle player;
};

_getObjectPosition = {
	switch (_this # 1) do {
		case "ground": {
			if (typeName (_this # 0) == "GROUP") then [{getPos leader (_this # 0)}, {getPos (_this # 0)}];
		};
		case "waypoint": {waypointPosition (_this # 0)};
		default {[-10000,0,0]};
	};
};

params ["_vehicle"];

if (getUserMFDValue _vehicle select USERMFDV_TAC_MOVE == 0) exitWith {};

if (isNil "hct_h60_tac_hookedObject") then {
	private _group = group player;
	private _waypointIdx = currentWaypoint _group;
	private _waypoints = (waypoints _group) select [_waypointIdx, 6];
	private _fixedWaypoints = _waypoints apply {[_x, "waypoint"]};
	private _hookableObjects = (getSensorTargets _vehicle) + _fixedWaypoints;
	if (!isNil "cTabBFTmembers") then {
		_hookableObjects = _hookableObjects + (cTabBFTgroups apply {[group (_x # 0), "ground", "friendly"]});
	};

	// _hookableObjects
	private _cursorPos = [] call hct_h60_mfd_fnc_tac_cursorToWorld;
	private _nearestObject = nil;
	{
		if (isNil "_nearestObject") then {
			_nearestObject = _x;
			continue;
		};
		private _nearestPosition = _nearestObject call _getObjectPosition;
		private _position = _x call _getObjectPosition;
		if (_cursorPos distance2D _nearestPosition > _cursorPos distance2D _position) then {
			_nearestObject = _x;
		};
	} forEach _hookableObjects;

	private _worldSize = [] call BIS_fnc_mapSize;
	private _zoomLevel = _vehicle getVariable ["MAP_ZoomMult", 1];
	private _hookDistance = _worldSize / _zoomLevel * 0.02;


	if (isNil "_nearestObject") exitWith {
    _vehicle setUserMFDValue [USERMFDV_TAC_MOVE, 1];
	};
	if (_cursorPos distance2D (_nearestObject call _getObjectPosition) > _hookDistance) exitWith {
    _vehicle setUserMFDValue [USERMFDV_TAC_MOVE, 1];
	};
	hct_h60_tac_hookedObject = _nearestObject;
};

if (!isNil "hct_h60_tac_hookedObject") then {
	private _hookInfo = hct_h60_tac_hookedObject call hct_h60_mfd_fnc_tac_getHookInfo;
	_vehicle setUserMFDText [USERMFDT_HOOK1, _hookInfo # 0];
	_vehicle setUserMFDText [USERMFDT_HOOK2, _hookInfo # 1];
	_vehicle setUserMFDText [USERMFDT_HOOK3, _hookInfo # 2];
	_vehicle setUserMFDText [USERMFDT_HOOK4, _hookInfo # 3];
  _vehicle setUserMFDValue [USERMFDV_TAC_MOVE, 2];
};
