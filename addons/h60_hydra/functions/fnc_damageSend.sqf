/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_damageSend
Description: Server side. Sends each machine the damage for the units it owns,
    in one event.
Parameters: _victims    - array of victims, see hct_h60_hydra_fnc_damageApply
            _source     - aircraft that fired
            _instigator - crew member that fired
            _type       - ACE damage type
Returns: Nothing
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
params ["_victims", "_source", "_instigator", "_type"];

private _local   = [];
private _byOwner = createHashMap;
{
    private _unit = _x # 0;
    if (isNull _unit) then {continue};
    if (local _unit) then {
        _local pushBack _x;
    } else {
        (_byOwner getOrDefault [owner _unit, [], true]) pushBack _x;
    };
} forEach _victims;

if (_local isNotEqualTo []) then {
    [_local, _source, _instigator, _type] call hct_h60_hydra_fnc_damageApply;
};
{
    ["hct_h60_hydra_damageApply", [_y, _source, _instigator, _type], _x] call CBA_fnc_ownerEvent;
} forEach _byOwner;
