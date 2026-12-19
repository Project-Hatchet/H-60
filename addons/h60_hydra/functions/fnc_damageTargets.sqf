/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_damageTargets
Description: Finds the people a warhead can hurt, on foot and in vehicles, and
    how exposed each is.
Parameters: _pos    - centre ASL
            _radius - metres
Returns: Array of [unit, exposure], 1 being in the open
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
params ["_pos", "_radius"];

private _units = [];
{
    if (_x isKindOf "CAManBase") then {
        _units pushBack [_x, 1];
    } else {
        private _veh      = _x;
        private _armoured = _veh isKindOf "Tank" || {_veh isKindOf "Wheeled_APC_F"};
        private _open     = _veh isKindOf "StaticWeapon";
        {
            private _gain = [0.5, 1] select _open;
            if (_armoured) then {_gain = [0, 0.5] select (isTurnedOut _x)};
            if (_gain > 0) then {_units pushBack [_x, _gain]};
        } forEach crew _veh;
    };
} forEach ((ASLToAGL _pos) nearEntities [["CAManBase", "LandVehicle", "Air", "Ship"], _radius]);

_units
