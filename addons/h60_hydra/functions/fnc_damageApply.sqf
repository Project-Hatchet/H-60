/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_damageApply
Description: Applies scripted warhead damage to the units this machine owns, a
    few wounds a frame: ACE medical takes about a millisecond for each.
Parameters: _victims    - array of [unit, wounds, damage, suppression]:
                          wounds is ACE's, an array of [body part, damage];
                          damage is used without ACE medical, 1 being lethal,
                          and 0 only suppresses; suppression defaults to 0
            _source     - aircraft that fired
            _instigator - crew member that fired
            _type       - ACE damage type
Returns: Nothing
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_victims", "_source", "_instigator", "_type"];

hct_h60_hydra_damageJobs append (_victims apply {[_x, _source, _instigator, _type]});

if (hct_h60_hydra_damagePfh != -1 || {hct_h60_hydra_damageJobs isEqualTo []}) exitWith {};
hct_h60_hydra_damagePfh = [{
    private _left = DAMAGE_WOUNDS_PER_FRAME;
    while {_left > 0 && {hct_h60_hydra_damageJobs isNotEqualTo []}} do {
        _left = _left - ((hct_h60_hydra_damageJobs deleteAt 0) call hct_h60_hydra_fnc_damageUnit);
    };
    if (hct_h60_hydra_damageJobs isEqualTo []) then {
        [hct_h60_hydra_damagePfh] call CBA_fnc_removePerFrameHandler;
        hct_h60_hydra_damagePfh = -1;
    };
}] call CBA_fnc_addPerFrameHandler;
