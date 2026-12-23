/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_damageUnit
Description: Applies scripted warhead damage to one unit this machine owns,
    through ACE medical when it is loaded, and suppresses it if it is AI.
Parameters: _victim     - see hct_h60_hydra_fnc_damageApply
            _source     - aircraft that fired
            _instigator - crew member that fired
            _type       - ACE damage type
Returns: Number of wounds given
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
params ["_victim", "_source", "_instigator", "_type"];
_victim params ["_unit", "_wounds", "_damage", ["_suppression", 0]];

if (!local _unit || {!alive _unit}) exitWith {0};

if (_suppression > 0 && {!isPlayer _unit}) then {
    _unit setSuppression ((getSuppression _unit + _suppression) min 1);
};
if (_damage <= 0 || {!isDamageAllowed _unit}) exitWith {0};

if (isNil "ace_medical_fnc_addDamageToUnit") exitWith {
    _unit setDamage [(damage _unit + _damage) min 1, true, _source, _instigator];
    1
};
private _killer = [_instigator, _source] select (isNull _instigator);
// Not overriding invulnerability, so ACE leaves out units its medical keeps from harm
{
    [_unit, _x # 1, _x # 0, _type, _killer, [], false] call ace_medical_fnc_addDamageToUnit;
} forEach _wounds;

count _wounds
