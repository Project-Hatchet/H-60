/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_payloadConfig
Description: A rocket's or submunition's fuze, fragments and pattern, from its
    CfgAmmo config, read once.
Parameters: _ammo - CfgAmmo class
Returns: [fuze, fragments, pattern]
    fuze      - [burst short of the set range (m), 0 with no fuze,
                burst height above the target (m), time from burst to impact (s),
                least and most range the fuze can be set to (m)]
    fragments - [[fragments per steradian, reach (m)] and its chance in turn,
                for selectRandomWeighted, [] with none, cone half-angle (deg),
                0 for all round, damage per hit, ACE damage type,
                [range it starts to fall at, range it stops at (m), share of
                it left there], whether body armour reduces it,
                [speed added at release (m/s), drag (-airFriction)] of a cone's
                submunition]
    pattern   - rows of [range, length, width] (m), [] for the engine's own
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_ammo"];

hct_h60_hydra_payloadConfigs getOrDefaultCall [_ammo, {
    private _cfg     = configFile >> "CfgAmmo" >> _ammo;
    private _cone    = getNumber (_cfg >> "hct_fragCone");
    private _count   = getNumber (_cfg >> "hct_fragCount");
    private _radii   = getArray (_cfg >> "hct_fragRadii");
    private _falloff = getArray (_cfg >> "hct_fragFalloff");
    private _max     = getNumber (_cfg >> "hct_fuzeMaxRange");
    private _sources = [];
    if (_count > 0) then {
        private _solidAngle = [4 * pi, 2 * pi * (1 - cos _cone)] select (_cone > 0);
        _sources append [[_count / _solidAngle, getNumber (_cfg >> "hct_fragReach")], 1];
    };
    // A radius hits 90% of prone people in the open at its edge
    for "_i" from 0 to (count _radii - 2) step 2 do {
        private _radius = _radii # _i;
        _sources append [[-(ln 0.1) / HYDRA_AREA_PRONE * _radius ^ 2, _radius / HYDRA_FRAG_FULL], _radii # (_i + 1)];
    };
    [
        [
            getNumber (_cfg >> "hct_fuzeShort"),
            getNumber (_cfg >> "hct_fuzeHeight"),
            getNumber (_cfg >> "hct_fuzeFall"),
            getNumber (_cfg >> "hct_fuzeMinRange"),
            [1e6, _max] select (_max > 0)
        ],
        [
            _sources,
            _cone,
            getNumber (_cfg >> "hct_fragDamage"),
            getText (_cfg >> "hct_fragType"),
            [[0, 1, 1], _falloff] select (_falloff isNotEqualTo []),
            getNumber (_cfg >> "hct_fragArmour") > 0,
            [getNumber (_cfg >> "submunitionInitSpeed"), (-getNumber (configFile >> "CfgAmmo" >> getText (_cfg >> "submunitionAmmo") >> "airFriction")) max 0]
        ],
        getArray (_cfg >> "hct_pattern")
    ]
}, true]
