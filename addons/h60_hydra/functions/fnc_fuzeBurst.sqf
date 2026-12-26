/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_fuzeBurst
Description: Releases a rocket's payload along the rocket's path. The payload
    leaves along the body, which keeps its launch direction, so the body is
    turned onto the path first. How far it has flown by its time depends on the
    frame rate, so the rocket is moved along its path to its distance. The range
    it was set to is kept for its damage.
Parameters: _rocket   - the rocket, local
            _launch   - where it was launched from ASL
            _distance - how far from there it bursts (m)
Returns: Nothing
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_rocket", "_launch", "_distance"];

if (isNull _rocket) exitWith {};

private _pos   = getPosASL _rocket;
private _dir   = vectorNormalized velocity _rocket;
private _over  = (((_launch vectorDistance _pos) - _distance) min HYDRA_FUZE_BACK) max -HYDRA_FUZE_FORWARD;
private _burst = _pos vectorDiff (_dir vectorMultiply _over);
_rocket setPosASL _burst;
_rocket setVectorDirAndUp [_dir, vectorNormalized ((_dir vectorCrossProduct [0, 0, 1]) vectorCrossProduct _dir)];

([typeOf _rocket] call hct_h60_hydra_fnc_payloadConfig) params ["_fuze"];
private _range = (_launch vectorDistance _burst) + (_fuze # 0);
_rocket setVariable ["hct_h60_hydra_range", _range];
triggerAmmo _rocket;
