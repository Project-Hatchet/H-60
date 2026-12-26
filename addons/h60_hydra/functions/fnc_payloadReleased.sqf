/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_payloadReleased
Description: SubmunitionCreated handler, on the machine that owns the rocket.
    Throws the rocket's fragments (the flechettes that are not drawn) from its
    burst, once. From the AH-64D (fza_hydra_fnc_payloadReleased), without its
    submunition and dud handling.
Parameters: Schema of the "SubmunitionCreated" event handler.
Returns: Nothing
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
params ["_rocket", "", "_pos"];

if (_rocket getVariable ["hct_h60_hydra_released", false]) exitWith {};
_rocket setVariable ["hct_h60_hydra_released", true];

private _parents = _rocket getVariable ["hct_h60_hydra_payload", []];
private _frag    = ([typeOf _rocket] call hct_h60_hydra_fnc_payloadConfig) # 1;
if ((_frag # 0) isEqualTo []) exitWith {};

// Less damage to people the further the rocket flew before it burst
(_frag # 4) params ["_from", "_to", "_least"];
private _scale = linearConversion [_from, _to, _rocket getVariable ["hct_h60_hydra_range", 0], 1, _least, true];
private _axis  = vectorNormalized velocity _rocket;
private _speed = vectorMagnitude velocity _rocket;
[typeOf _rocket, _pos, _axis, _parents, 0, _scale, _speed] call hct_h60_hydra_fnc_fragQueue;
