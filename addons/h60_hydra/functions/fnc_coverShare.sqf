/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_coverShare
Description: The share of fragments one surface lets through, by the first of
    HYDRA_FRAG_COVER in its penetration material. Terrain lets none.
Parameters: _object  - what was hit, objNull for terrain
            _surface - its penetration material, from lineIntersectsSurfaces
Returns: 0 to 1
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_object", "_surface"];

if (isNull _object) exitWith {0};
hct_h60_hydra_coverShares getOrDefaultCall [_surface, {
    private _name  = toLowerANSI _surface;
    private _cover = HYDRA_FRAG_COVER;
    private _index = _cover findIf {(_x # 0) in _name};
    if (_index == -1) then {0} else {_cover # _index # 1}
}, true]
