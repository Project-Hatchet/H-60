/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_payloadFired
Description: Fired handler of the rocket pod, on the machine that owns the
    rocket. Sets a payload rocket (the M255A1 flechette, the M264 smoke) to burst short of its
    target. The AH-64D sets its fuze by time of flight from its sight's range;
    the H-60 has no rocket sight, so the range is the ground along the rocket's
    line of fire. The rocket bursts once it has flown that far, less the
    distance its payload needs to spread (hct_fuzeShort). Other range sources
    (FLIR lock, laser) can be added where _point is set.
Parameters: Schema of the "fired" event handler.
Returns: Nothing
---------------------------------------------------------------------------- */
params ["_heli", "", "", "", "_ammo", "", "_rocket"];

if (isNull _rocket || {!local _rocket}) exitWith {};

(([_ammo] call hct_h60_hydra_fnc_payloadConfig) # 0) params ["_short", "", "", "_min", "_max"];
if (_short <= 0) exitWith {}; // not a payload rocket

private _parents = getShotParents _rocket;
private _launch  = getPosASL _rocket;
_rocket setVariable ["hct_h60_hydra_payload", _parents];
_rocket addEventHandler ["SubmunitionCreated", {_this call hct_h60_hydra_fnc_payloadReleased}];

// Dust only when the body hits something, not when it bursts or runs out of time
_rocket addEventHandler ["HitPart", {
    params ["_rocket", "", "", "_pos"];
    _rocket removeEventHandler [_thisEvent, _thisEventHandler];
    if (surfaceIsWater _pos && {_pos # 2 < 1}) exitWith {};
    ["hct_h60_hydra_impact", [_pos]] call CBA_fnc_globalEvent;
}];

// The range is the ground along the rocket's line of fire, or the fuze's most when it meets none
private _end    = _launch vectorAdd ((vectorDir _rocket) vectorMultiply _max);
private _ground = terrainIntersectAtASL [_launch, _end];
private _point  = [_ground, _end] select (_ground isEqualTo [0, 0, 0]);

private _distance = (((_launch vectorDistance _point) max _min) min _max) - _short;

// Watched every frame: the rocket covers 20 m or more a frame, and fnc_fuzeBurst puts it
// back onto its distance before it releases. The rocket falls below its line of fire, so it
// can meet the ground before that distance: it also bursts once the ground is closer along
// its path than the fuze's standoff, but never before the fuze's least range.
[{
    params ["_args", "_handle"];
    _args params ["_rocket", "_launch", "_distance", "_arm", "_short"];
    if (isNull _rocket) exitWith {[_handle] call CBA_fnc_removePerFrameHandler};
    private _pos   = getPosASL _rocket;
    private _flown = _launch vectorDistance _pos;
    if (_flown < _arm) exitWith {};
    private _ahead = _pos vectorAdd ((vectorNormalized velocity _rocket) vectorMultiply _short);
    if (_flown < _distance && {!terrainIntersectASL [_pos, _ahead]}) exitWith {};
    [_handle] call CBA_fnc_removePerFrameHandler;
    [_rocket, _launch, _distance min _flown] call hct_h60_hydra_fnc_fuzeBurst;
}, 0, [_rocket, _launch, _distance, (_min - _short) max 0, _short]] call CBA_fnc_addPerFrameHandler;
