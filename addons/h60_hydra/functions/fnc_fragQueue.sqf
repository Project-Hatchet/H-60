/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_fragQueue
Description: Gathers the bursts of a ripple that are close together, and sends
    them to the server in one event.
Parameters: _ammo    - CfgAmmo class of what burst
            _pos     - burst position ASL
            _axis    - direction of its cone, unused all round
            _parents - getShotParents of the rocket
            _duds    - duds to leave, default none
            _scale   - share of its damage to people, default 1; a batch uses
                       that of its first burst
            _speed   - (optional) the rocket's speed at a cone's release, so
                       the fragments fall on their way
Returns: Nothing
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_ammo", "_pos", "_axis", "_parents", ["_duds", 0], ["_scale", 1], ["_speed", 0]];

private _frag    = ([_ammo] call hct_h60_hydra_fnc_payloadConfig) # 1;
private _sources = _frag # 0;
if (_sources isEqualTo []) exitWith {};
private _emitter = [_pos, _axis] + (selectRandomWeighted _sources);
if (_speed > 0) then {
    (_frag # 6) params ["_added", "_drag"];
    _emitter append [_speed + _added, _drag];
};

private _index = hct_h60_hydra_fragBatches findIf {
    _x params ["_batchAmmo", "_emitters", "_batchParents"];
    _batchAmmo == _ammo && {_batchParents isEqualTo _parents} && {((_emitters # 0 # 0) vectorDistance _pos) < HYDRA_FRAG_BATCH_DIST}
};
if (_index != -1) exitWith {
    private _batch = hct_h60_hydra_fragBatches # _index;
    (_batch # 1) pushBack _emitter;
    _batch set [3, (_batch # 3) + _duds];
};

private _batch = [_ammo, [_emitter], _parents, _duds, _scale];
hct_h60_hydra_fragBatches pushBack _batch;
[{
    hct_h60_hydra_fragBatches deleteAt (hct_h60_hydra_fragBatches find _this);
    ["hct_h60_hydra_frag", _this] call CBA_fnc_serverEvent;
}, _batch, HYDRA_FRAG_BATCH_TIME] call CBA_fnc_waitAndExecute;
