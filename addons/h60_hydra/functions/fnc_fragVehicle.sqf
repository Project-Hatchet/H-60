/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_fragVehicle
Description: The tyres and glass of a vehicle that fragments hit, each only by
    the bursts on its side of the vehicle. The glass of an armoured one holds,
    and its tyres take more.
Parameters: _veh      - the vehicle
            _emitters - bursts, see hct_h60_hydra_fnc_fragField
            _frag     - fragments, see hct_h60_hydra_fnc_payloadConfig
Returns: Array of [hit point index, damage], for hct_h60_hydra_fnc_damageVehicle
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_veh", "_emitters", "_frag"];

if (!alive _veh) exitWith {[]};

private _centre  = aimPos _veh;
private _bursts  = [_centre, _emitters, _frag # 1] call hct_h60_hydra_fnc_fragDensity;
if (_bursts isEqualTo []) exitWith {[]};
// Each burst traced: what gets past cover, and which way it is across the ground from the middle of the vehicle's shape
(boundingBoxReal [_veh, "Geometry"]) params ["_low", "_high"];
private _middle  = (_low vectorAdd _high) vectorMultiply 0.5;
private _total   = 0;
private _traced  = 0;
private _density = 0;
private _from    = [];
{
    _x params ["_perMetre", "_burst"];
    _total = _total + _perMetre;
    if (_forEachIndex < HYDRA_FRAG_EMITTERS) then {
        _traced = _traced + _perMetre;
        private _pos     = _emitters # _burst # 0;
        private _through = _perMetre * ([_pos, _centre, _veh] call hct_h60_hydra_fnc_fragCover);
        _density = _density + _through;
        private _dir = (_veh worldToModelVisual ASLToAGL _pos) vectorDiff _middle;
        _from pushBack [_through, [_dir # 0, _dir # 1, 0]];
    };
} forEach _bursts;
// The rest are taken to get through as much
private _rest = _total / _traced;
if (_density * _rest < 0.02) exitWith {[]};

private _armoured = [_veh] call hct_h60_hydra_fnc_carArmoured;
(getAllHitPointsDamage _veh) params [["_names", []], ["_selections", []], ["_damages", []]];
private _parts = [];
{
    private _name  = toLowerANSI _x;
    private _wheel = "wheel" in _name;
    if (!_wheel && {_armoured || {!("glass" in _name)}}) then {continue};
    if (_selections # _forEachIndex == "" || {_damages # _forEachIndex >= 1}) then {continue};

    // Only the bursts on its side reach it; one without a place in the model takes them all
    private _place  = _veh selectionPosition [_selections # _forEachIndex, "HitPoints"];
    private _facing = _density;
    if (_place isNotEqualTo [0, 0, 0]) then {
        private _at = _place vectorDiff _middle;
        _at set [2, 0];
        _facing = 0;
        {
            _x params ["_through", "_dir"];
            if ((_at vectorDotProduct _dir) > 0) then {_facing = _facing + _through};
        } forEach _from;
    };
    if (_facing <= 0) then {continue};

    private _hits = [_facing * _rest * ([HYDRA_AREA_GLASS, HYDRA_AREA_TYRE] select _wheel)] call hct_h60_hydra_fnc_fragHits;
    if (_hits > 0) then {
        _parts pushBack [_forEachIndex, (_hits * ([0.5, 1] select (_wheel && !_armoured))) min 1];
    };
} forEach _names;

_parts
