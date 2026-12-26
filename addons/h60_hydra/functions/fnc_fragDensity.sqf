/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_fragDensity
Description: How many fragments from each burst cross each square metre at a
    point, with nothing in the way.
Parameters: _point    - position ASL
            _emitters - bursts, see hct_h60_hydra_fnc_fragField
            _cone     - cone half-angle (deg), 0 for all round
Returns: Array of [fragments per m2, index of the burst], most first
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_point", "_emitters", "_cone"];

private _bursts = [];
{
    _x params ["_pos", "_axis", "_density", "_reach", ["_speed", 0], ["_drag", 0]];
    private _to   = _point vectorDiff _pos;
    private _dist = (vectorMagnitude _to) max 1;
    if (_dist >= _reach) then {continue};
    private _weight = 1;
    if (_cone > 0) then {
        // Those reaching the point left aimed above it by as far as they fall on the way
        private _aim = _to;
        if (_speed > 0) then {_aim = _to vectorAdd [0, 0, HYDRA_FRAG_DROP(_dist,_speed,_drag)]};
        // Thicker towards the middle of the cone
        private _angle = acos ((((_aim vectorDotProduct _axis) / vectorMagnitude _aim) min 1) max -1);
        _weight = 2 * (1 - (_angle / _cone) ^ 2);
    };
    if (_weight <= 0) then {continue};
    _bursts pushBack [
        _density * _weight / (_dist ^ 2) * (linearConversion [HYDRA_FRAG_FULL * _reach, _reach, _dist, 1, 0, true]),
        _forEachIndex
    ];
} forEach _emitters;

_bursts sort false;
_bursts
