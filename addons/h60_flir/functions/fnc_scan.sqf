/*
 * hct_h60_flir_fnc_scan
 *
 * Points the EOS along a running scan, every frame on each pilot's machine (fnc_setScan).
 *
 * params [(object) vehicle, (array) scan state]
 */

params ["_vehicle", "_scan"];

private _heading = (getDirVisual _vehicle) + (_scan # 1) + ((_scan call hct_h60_flir_fnc_getScanPhase) # 0);
private _elevation = _scan # 2;

// the engine ignores a direction while it holds a target
if ((getPilotCameraTarget _vehicle) # 0) then {_vehicle setPilotCameraTarget objNull};
_vehicle setPilotCameraDirection (_vehicle vectorWorldToModelVisual [
  (sin _heading) * (cos _elevation),
  (cos _heading) * (cos _elevation),
  sin _elevation
]);
