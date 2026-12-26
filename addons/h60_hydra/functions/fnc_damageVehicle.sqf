/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_damageVehicle
Description: Adds damage to parts of a vehicle, on the machine that owns it.
Parameters: _veh        - the vehicle
            _parts      - array of [hit point index, damage to add]
            _source     - what caused it
            _instigator - who caused it
Returns: Nothing
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
params ["_veh", "_parts", "_source", "_instigator"];

if (!local _veh || {!alive _veh} || {!isDamageAllowed _veh}) exitWith {};
{
    _x params ["_index", "_damage"];
    _veh setHitIndex [_index, ((_veh getHitIndex _index) + _damage) min 1, true, _source, _instigator];
} forEach _parts;
