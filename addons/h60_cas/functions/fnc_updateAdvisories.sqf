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

// Flares and chaff, -1 with no dispenser for it. Written out for their commas, like the APU's
private _flares = [_vehicle, "FLARE"] call hct_h60_weapons_fnc_getCmCount;
if (_flares > 0 && _flares < 30) then {
    [_vehicle, "FLARE LOW", {private _count = [_this # 0, "FLARE"] call hct_h60_weapons_fnc_getCmCount; _count > 0 && _count < 30}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};
if (_flares == 0) then {
    [_vehicle, "FLARE OUT", {([_this # 0, "FLARE"] call hct_h60_weapons_fnc_getCmCount) == 0}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};
private _chaff = [_vehicle, "CHAFF"] call hct_h60_weapons_fnc_getCmCount;
if (_chaff > 0 && _chaff < 10) then {
    [_vehicle, "CHAFF LOW", {private _count = [_this # 0, "CHAFF"] call hct_h60_weapons_fnc_getCmCount; _count > 0 && _count < 10}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};
if (_chaff == 0) then {
    [_vehicle, "CHAFF OUT", {([_this # 0, "CHAFF"] call hct_h60_weapons_fnc_getCmCount) == 0}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};

// The dispensers' own arming, on the FMS CMWS CONTROL page
if !(_vehicle getVariable ["hct_h60_weapons_cmws_isSafe", true]) then {
    [_vehicle, "DISP ARMED", {!((_this # 0) getVariable ["hct_h60_weapons_cmws_isSafe", true])}, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};
// AUTO cannot work with the CMWS failed: tells the crew to go to BYPASS and release by hand
private _goBypass = {
    params ["_vehicle"];
    !(_vehicle getVariable ["hct_h60_weapons_cmws_isBypass", false])
    && {(_vehicle getHitPointDamage "hitRWR") > 0.5}
    && {getNumber (configOf _vehicle >> "incomingMissileDetectionSystem") > 0}
};
if ([_vehicle] call _goBypass) then {
    [_vehicle, "DISP GO BYPASS", _goBypass, false, true] call hct_h60_cas_fnc_registerCautionAdvisory;
};

ADVISORY("LANDING LIGHT ON",(((_this # 0) animationSourcePhase "LandingLight_Show") > 0.5))

ADVISORY("LRD LASE DES",(!(isNull (laserTarget _vehicle))))

[_vehicle, true] call hct_h60_cas_fnc_clearCautionsList;
