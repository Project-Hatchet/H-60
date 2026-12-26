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

ADDON = true;
