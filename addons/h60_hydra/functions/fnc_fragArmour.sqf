/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_fragArmour
Description: The armour at a random place on a body part, worked out from the
    uniform, vest and headgear configs the way ACE medical counts it: damage is
    divided by it.
Parameters: _unit - the person
            _part - ACE body part
Returns: Armour, that of bare skin without ACE medical
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_unit", "_part"];

if (isNil "ace_medical_fnc_addDamageToUnit") exitWith {HYDRA_ARMOUR_SKIN};

private _hitPoint = switch (_part) do {
    case "Head": {selectRandomWeighted ["HitHead", 0.5, "HitFace", 0.3, "HitNeck", 0.2]};
    case "Body": {selectRandomWeighted ["HitChest", 0.35, "HitDiaphragm", 0.25, "HitAbdomen", 0.2, "HitPelvis", 0.2]};
    default {"Hit" + _part};
};

private _uniform = uniform _unit;
if (_uniform isEqualTo "") then {_uniform = getText (configOf _unit >> "nakedUniform")};

private _armour = 0;
{
    if (_x isEqualTo "") then {continue};
    _armour = _armour + (hct_h60_hydra_armourCache getOrDefaultCall [_x + "$" + _hitPoint, {
        private _info = configFile >> "CfgWeapons" >> _x >> "ItemInfo";
        private _type = getNumber (_info >> "type");
        private _itemArmour = 0;
        if (_type == 801) then {
            private _unitCfg = configFile >> "CfgVehicles" >> getText (_info >> "uniformClass");
            _itemArmour = getNumber (_unitCfg >> "armor") * (1 max getNumber (_unitCfg >> "HitPoints" >> _hitPoint >> "armor"));
        } else {
            private _entry = configProperties [_info >> "HitpointsProtectionInfo", "getText (_x >> 'hitpointName') == _hitPoint"] param [0, configNull];
            if (isNull _entry) exitWith {};
            _itemArmour = getNumber (_entry >> "armor");
            // Heavy vests and helmets count for less the more they let through
            if (_itemArmour > ([4, 2] select (_type == 605)) * 6) then {
                private _pass = 0.1 max getNumber (_entry >> "passThrough") min 1;
                _itemArmour = (log (_itemArmour / (_pass ^ ([1, 0.6] select (_type == 701))))) * 10;
            };
        };
        _itemArmour
    }, true]);
} forEach [_uniform, vest _unit, headgear _unit];

_armour max 1
