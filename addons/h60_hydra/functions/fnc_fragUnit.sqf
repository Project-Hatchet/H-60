/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_fragUnit
Description: The fragments that hit one person. Every fragment counts, as how
    many are expected to cross the person's outline; only the bursts most likely
    to hit are traced, to the head, body and legs, so cover protects what is
    behind it, and the rest are taken to get through as much. The number that
    hit is random around what gets through.
Parameters: _unit     - the person
            _exposure - how exposed they are, see hct_h60_hydra_fnc_damageTargets
            _emitters - bursts, see hct_h60_hydra_fnc_fragField
            _frag     - fragments, see hct_h60_hydra_fnc_payloadConfig
            _scale    - share of their damage, default 1
Returns: A victim for hct_h60_hydra_fnc_damageApply, [] with neither hits nor
    suppression
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_unit", "_exposure", "_emitters", "_frag", ["_scale", 1]];
_frag params ["", "_cone", "_damage", "", "", "_armoured"];

if (!alive _unit) exitWith {[]};

// Each part: the point traced to, its share of the outline, the body parts there
private _veh    = vehicle _unit;
private _chest  = aimPos _unit;
private _area   = HYDRA_AREA_CROUCHED;
private _zones  = [[_chest, 1, ["Head", 0.15, "Body", 0.35, "LeftArm", 0.1, "RightArm", 0.1, "LeftLeg", 0.15, "RightLeg", 0.15]]];
if (_veh == _unit) then {
    private _eyes = eyePos _unit;
    private _feet = getPosASL _unit;
    private _tall = (_eyes # 2) - (_feet # 2);
    _area  = [[HYDRA_AREA_PRONE, HYDRA_AREA_CROUCHED] select (_tall > 0.7), HYDRA_AREA_STANDING] select (_tall > 1.3);
    _zones = [
        [_eyes, 0.15, ["Head", 1]],
        [_chest, 0.55, ["Body", 0.6, "LeftArm", 0.2, "RightArm", 0.2]],
        [(_chest vectorAdd _feet) vectorMultiply 0.5, 0.3, ["LeftLeg", 0.5, "RightLeg", 0.5]]
    ];
};

private _outline = _area * _exposure;
private _bursts  = [_chest, _emitters, _cone] call hct_h60_hydra_fnc_fragDensity;
private _total   = 0;
{_total = _total + (_x # 0) * _outline} forEach _bursts;
if (_total < 0.02) exitWith {[]};

private _suppression = [(0.3 + _total) min 1, 0] select (isPlayer _unit);

private _debug   = _cone > 0 && {missionNamespace getVariable ["hct_h60_hydra_fragDebug", false]};
private _traces  = [];
private _through = _zones apply {0};
private _traced  = 0;
{
    _x params ["_density", "_burst"];
    private _pos = _emitters # _burst # 0;
    _traced = _traced + _density * _outline;
    {
        _x params ["_point", "_share"];
        private _pass = [_pos, _point, _unit, _veh] call hct_h60_hydra_fnc_fragCover;
        _through set [_forEachIndex, (_through # _forEachIndex) + _density * _outline * _share * _pass];
        if (_debug) then {_traces pushBack [_pos, _point, _pass]};
    } forEach _zones;
} forEach (_bursts select [0, HYDRA_FRAG_EMITTERS]);

_through = _through apply {_x * _total / _traced};

private _mean = 0;
{_mean = _mean + _x} forEach _through;
private _hits = [_mean] call hct_h60_hydra_fnc_fragHits;
if (_debug) then {["hct_h60_hydra_fragDebugUnit", [_unit, _traces, _mean, _hits]] call CBA_fnc_globalEvent};
if (_hits == 0) exitWith {[[], [_unit, [], 0, _suppression]] select (_suppression > 0)};

private _wounds  = createHashMap;
private _vanilla = 0;
for "_i" from 1 to _hits do {
    private _part = selectRandomWeighted ((_zones selectRandomWeighted _through) # 2);
    private _armour = if (_armoured) then {[_unit, _part] call hct_h60_hydra_fnc_fragArmour} else {1};
    _wounds set [_part, (_wounds getOrDefault [_part, 0]) + _damage * _scale / _armour];
    _vanilla = _vanilla + (switch (_part) do {
        case "Head": {1};
        case "Body": {0.4};
        default {0.15};
    });
};

[_unit, (keys _wounds) apply {[_x, _wounds get _x]}, (_vanilla * _scale) min 1, _suppression]
