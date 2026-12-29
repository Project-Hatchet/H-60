#include "script_component.hpp"
/*
 * hct_h60_flir_fnc_setScan
 *
 * Starts or stops the EOS scan: a side to side sweep, level with the horizon, centred on
 * where the EOS is looking when it starts. The centre stays at the same angle off the nose,
 * so the sweep turns with the aircraft.
 * Called while a scan runs, it applies the current width, rate and zoom from where the
 * sweep has got to.
 *
 * State, on the vehicle and sent only when it changes - "hct_h60_flir_scan", [] when off:
 *   [start time, centre (deg off the nose), elevation (deg), start offset (deg),
 *    start direction (1 right / -1 left), half width (deg), rate (deg/s)]
 *
 * params [(object) vehicle, (boolean) on]
 */

#define RATE_LOW 0.3  // fields of view per second
#define RATE_HIGH 0.5

params ["_vehicle", "_on"];

private _scan = _vehicle getVariable ["hct_h60_flir_scan", []];

if (!_on) exitWith {
  if (_scan isEqualTo []) exitWith {};
  _vehicle setVariable ["hct_h60_flir_scan", [], true];
  // both pilots end on the same direction
  [getPilotCameraDirection _vehicle, objNull, objNull, true] call hct_h60_flir_fnc_syncPilotCamera;
};

private _centre = 0;
private _elevation = 0;
private _offset = 0;
private _dir = 1;

if (_scan isEqualTo []) then {
  (([_vehicle] call hct_h60_flir_fnc_getLookDir) call CBA_fnc_vect2Polar) params ["", "_bearing", "_lookElevation"];
  _centre = _bearing - (getDirVisual _vehicle);
  _elevation = _lookElevation;
  // the scan replaces any lock, for both pilots
  [[], objNull, objNull, true] call hct_h60_flir_fnc_syncPilotCamera;
} else {
  _centre = _scan # 1;
  _elevation = _scan # 2;
  (_scan call hct_h60_flir_fnc_getScanPhase) params ["_offsetNow", "_dirNow"];
  _offset = _offsetNow;
  _dir = _dirNow;
};

private _halfWidth = _vehicle getVariable ["hct_h60_flir_scanWidth", 15];
// the field of view in degrees, as fnc_setStabilization works it out
private _rate = ([RATE_LOW, RATE_HIGH] select (_vehicle getVariable ["hct_h60_flir_scanRateHigh", false])) * 2 * (atan hct_h60_flir_FOV);

// Narrowed while outside the new edge: come back in at the scan rate, then sweep
private _startTime = cba_missionTime;
if (abs _offset > _halfWidth) then {
  _dir = [1, -1] select (_offset > 0);
  _startTime = _startTime + ((abs _offset - _halfWidth) / _rate);
  _offset = -_dir * _halfWidth;
};

_vehicle setVariable ["hct_h60_flir_scan", [_startTime, _centre, _elevation, _offset, _dir, _halfWidth, _rate], true];
