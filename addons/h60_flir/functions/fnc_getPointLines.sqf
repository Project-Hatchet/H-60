/*
 * hct_h60_flir_fnc_getPointLines
 *
 * The FMS's EOS POINT CONTROL page: the point the EOS is looking at - what it is locked on,
 * or else whatever its line of sight meets first (out to 16 km). Dashes when it is stowed or
 * looking at the sky.
 *
 * params [(object) vehicle]
 * returns [(string) grid, (string) bearing / distance, (string) elevation]
 */

#define M_TO_NM 0.000539957
#define M_TO_FT 3.28084

params ["_vehicle"];

private _noPoint = ["----- ----", "---/--.-NM", "----FT"];
if (_vehicle getVariable ["hct_h60_flir_stowed", true]) exitWith {_noPoint};

private _trackedObj = hct_h60_flir_pilotCameraTarget param [2, objNull];
getPilotCameraTarget _vehicle params ["_isTracking", "_targetPos"];

private _pointASL = [];
if (!isNull _trackedObj) then {
  _pointASL = getPosASL _trackedObj;
} else {
  if (_isTracking) then {
    _pointASL = _targetPos;
  } else {
    (([_vehicle] call hct_h60_flir_fnc_getLookDir) call CBA_fnc_vect2Polar) params ["", "_azimuth", "_elevation"];
    private _origin = _vehicle modelToWorldVisualWorld (getPilotCameraPosition _vehicle);
    private _hit = [_origin, _azimuth, _elevation, _vehicle] call hct_h60_flir_fnc_intersectAtPolar;
    if (!isNil "_hit") then {_pointASL = _hit # 0};
  };
};
if (_pointASL isEqualTo []) exitWith {_noPoint};

([worldName] call ace_common_fnc_getMGRSdata) params ["_zone", "_square"];
([ASLToAGL _pointASL] call ace_common_fnc_getMapGridFromPos) params ["_easting", "_northing"];
private _bearing = (round (_vehicle getDir _pointASL)) % 360;

[
  format ["%1 %2 %3 %4", _zone, _square, _easting, _northing],
  format ["%1/%2NM", [_bearing, 3] call CBA_fnc_formatNumber, ((_vehicle distance2D _pointASL) * M_TO_NM) toFixed 1],
  format ["%1FT", round ((_pointASL # 2) * M_TO_FT)]
]
