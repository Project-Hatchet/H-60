/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_fragHits
Description: How many fragments hit something when this many are expected to,
    at random (Poisson distributed).
Parameters: _mean - how many are expected to
Returns: Number of hits, HYDRA_FRAG_MAX_HITS at most
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_mean"];

private _hits  = 0;
private _limit = exp (-_mean);
private _roll  = random 1;
while {_roll > _limit && {_hits < HYDRA_FRAG_MAX_HITS}} do {
    _hits = _hits + 1;
    _roll = _roll * random 1;
};

_hits
