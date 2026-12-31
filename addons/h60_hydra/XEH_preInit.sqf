#include "script_component.hpp"

ADDON = false;

#include "XEH_PREP.hpp"

// Flechette rocket state (see functions\fnc_payloadFired.sqf for the flow)
hct_h60_hydra_payloadConfigs = createHashMap;
hct_h60_hydra_armourCache    = createHashMap;
hct_h60_hydra_coverShares    = createHashMap;
hct_h60_hydra_fragBatches    = [];
hct_h60_hydra_fragJobs       = [];
hct_h60_hydra_fragPfh        = -1;
hct_h60_hydra_damageJobs     = [];
hct_h60_hydra_damagePfh      = -1;

// A burst's fragments are worked out on the server
["hct_h60_hydra_frag", {
    _this call hct_h60_hydra_fnc_fragField;
}] call CBA_fnc_addEventHandler;

["hct_h60_hydra_impact", {
    _this call hct_h60_hydra_fnc_impactDust;
}] call CBA_fnc_addEventHandler;

["hct_h60_hydra_damageApply", {
    _this call hct_h60_hydra_fnc_damageApply;
}] call CBA_fnc_addEventHandler;

["hct_h60_hydra_damageVehicle", {
    _this call hct_h60_hydra_fnc_damageVehicle;
}] call CBA_fnc_addEventHandler;

// In the editor, an aircraft's loadout is checked when its attributes are confirmed. The aircraft of
// a mission being opened are placed before this runs, so class event handlers never reach them: they
// are hooked, and checked, here. The class event handler is for those placed later.
if (is3DEN) then {
    private _fnc_hook = {
        params ["_heli"];
        _heli addEventHandler ["AttributesChanged3DEN", {
            params ["_heli"];
            [_heli] call hct_h60_hydra_fnc_edenZones;
        }];
    };
    {[_x] call _fnc_hook} forEach ((all3DENEntities param [0, []]) select {_x isKindOf "hct_H60_base"});
    ["hct_H60_base", "Init", _fnc_hook] call CBA_fnc_addClassEventHandler;
    [] call hct_h60_hydra_fnc_edenZones;
};

ADDON = true;
