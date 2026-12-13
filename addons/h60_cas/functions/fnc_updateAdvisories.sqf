#include "\z\vtx\addons\uh60_cas\script_component.hpp"
/*
 * hct_h60_cas_fnc_updateAdvisories
 *
 * handles occasional updates of the caution system
 *
 * params (array)[(object) vehicle]
 */

params ["_vehicle"];

#define ADVISORY(MESSAGE,CONDITION) \
    if(CONDITION) then { \
        [_vehicle, MESSAGE, {CONDITION}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory; \
    };

//HeliSim on-ground, from the owner (USERMFDV_ONGROUND 105)
ADVISORY("WOW",(((getUserMFDValue (_this # 0)) # USERMFDV_ONGROUND) > 0.5))

// Written out - the comma in getVariable's default would split the macro arguments
if (_vehicle getVariable ["bmkhs_apuOn", false]) then {
    [_vehicle, "APU ON", {(_this # 0) getVariable ["bmkhs_apuOn", false]}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};
if ((_vehicle getVariable ["bmkhs_apuGen", 0]) >= 1) then {
    [_vehicle, "APU GEN ON", {((_this # 0) getVariable ["bmkhs_apuGen", 0]) >= 1}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};

// The APU accumulator's recharge latch (fn_updateBackupPump): on below 2600 psi, off once it is full,
// which is also when the backup pump stops. The ACC LOW lamp reads the same (updateCautionPanel)
if (_vehicle getVariable ["hct_h60_helisim_accRecharge", false]) then {
    [_vehicle, "APU ACCUM LOW", {(_this # 0) getVariable ["hct_h60_helisim_accRecharge", false]}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};
if (_vehicle getVariable ["bmkhs_backupPumpOn", false]) then {
    [_vehicle, "BACK UP PUMP ON", {(_this # 0) getVariable ["bmkhs_backupPumpOn", false]}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};

if (_vehicle getVariable ["bmkhs_rotorBrakeOn", false]) then {
    [_vehicle, "ROTOR BRAKE ON", {(_this # 0) getVariable ["bmkhs_rotorBrakeOn", false]}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};

// The prime/boost pump: FUEL PUMP at APU BOOST, or an engine starter turning
private _primeBoost = {
    ((_this # 0) getVariable ["bmkhs_fuelPumpOn", false]) || {"STARTING" in ((_this # 0) getVariable ["bmkhs_engState", []])}
};
if ([_vehicle] call _primeBoost) then {
    [_vehicle, "PRIME BST PUMP ON", _primeBoost, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};

ADVISORY("BOOST PUMP 1 ON",((_this # 0) animationPhase "Switch_fuelboostpump1" == 0))
ADVISORY("BOOST PUMP 2 ON",((_this # 0) animationPhase "Switch_fuelboostpump2" == 0))

if ((_this # 0) magazineTurretAmmo ["60Rnd_CMFlareMagazine",[-1]] < 30 && (_this # 0) magazineTurretAmmo ["60Rnd_CMFlareMagazine",[-1]] > 0) then {
    [_vehicle, "FLARE LOW", {((_this # 0) magazineTurretAmmo ["60Rnd_CMFlareMagazine",[-1]] < 30 && (_this # 0) magazineTurretAmmo ["60Rnd_CMFlareMagazine",[-1]] > 0)}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};
if ((_this # 0) magazineTurretAmmo ["60Rnd_CMFlareMagazine",[-1]] == 0) then {
    [_vehicle, "FLARE OUT", {((_this # 0) magazineTurretAmmo ["60Rnd_CMFlareMagazine",[-1]] == 0)}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};

ADVISORY("LANDING LIGHT ON",(((_this # 0) animationSourcePhase "LandingLight_Show") > 0.5))

ADVISORY("LRD LASE DES",(!(isNull (laserTarget _vehicle))))

[_vehicle, true] call hct_h60_cas_fnc_clearCautionsList;
