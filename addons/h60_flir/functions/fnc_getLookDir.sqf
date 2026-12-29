/*
 * hct_h60_flir_fnc_getLookDir
 *
 * The world direction the EOS is looking in. A locked camera is steered onto its target, so
 * then it is the direction to the target.
 *
 * params [(object) vehicle]
 * returns (array) unit vector
 */

params ["_vehicle"];

private _origin = _vehicle modelToWorldVisualWorld (getPilotCameraPosition _vehicle);
private _trackedObj = hct_h60_flir_pilotCameraTarget param [2, objNull];
getPilotCameraTarget _vehicle params ["_isTracking", "_targetPos"];

switch (true) do {
  case (!isNull _trackedObj): {_origin vectorFromTo (getPosASLVisual _trackedObj)};
  case (_isTracking): {_origin vectorFromTo _targetPos};
  default {_vehicle vectorModelToWorldVisual (getPilotCameraDirection _vehicle)};
}
