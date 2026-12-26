/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_fragCover
Description: The share of fragments that get past what is between a burst and
    a point. People and what they carry do not block them.
Parameters: _from    - the burst ASL
            _to      - the point ASL
            _ignore1 - object to ignore
            _ignore2 - (optional) another
Returns: 0 to 1
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
params ["_from", "_to", "_ignore1", ["_ignore2", objNull]];

private _pass = 1;
{
    _x params ["", "", "_object", "_parent", "", ["_surface", ""]];
    // A rifle or helmet is its own object, its parent the person
    if (_object isKindOf "CAManBase" || {_parent isKindOf "CAManBase"}) then {continue};
    _pass = _pass * ([_object, _surface] call hct_h60_hydra_fnc_coverShare);
    if (_pass == 0) then {break};
} forEach lineIntersectsSurfaces [_from, _to, _ignore1, _ignore2, true, -1, "FIRE", "GEOM"];

_pass
