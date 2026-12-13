#include "script_component.hpp"
/*
 * hct_h60_cas_fnc_updateCautions
 *
 * updates the cautions list on the EICAS from HeliSim
 *
 * params (array)[(object) vehicle]
 */

params ["_vehicle"];
if (!local _vehicle || missionNamespace getVariable ["hct_h60_mfd_eicas_testing", false]) exitWith {};

// Caution labels by MFD slot: built once, not on every call (each second and
// on every hit)
if (isNil "hct_h60_cas_pylonLabels") then {
    hct_h60_cas_pylonLabels = createHashMapFromArray [
        [USERMFDV_L00, "GEN 1 FAIL"],
        [USERMFDV_L01, "HYD PUMP 1 FAIL"],
        [USERMFDV_L02, "FUEL 1 LOW"],
        [USERMFDV_L10, "CHIP ENG 1"],
        [USERMFDV_L11, "CHIP MAIN MDL SUMP"],
        [USERMFDV_L12, "MAIN XMSN PRES"],
        [USERMFDV_L13, "PRI SERVO 1 FAIL"],
        [USERMFDV_L14, "T/R SERVO 1 FAIL"],
        [USERMFDV_L15, "ENG 1 STARTER ON"],
        [USERMFDV_L20, "ENG 1 OIL PRESS"],
        [USERMFDV_L21, "ENG 2 OIL PRESS"],
        [USERMFDV_R00, "GEN 2 FAIL"],
        [USERMFDV_R01, "HYD PUMP 2 FAIL"],
        [USERMFDV_R02, "FUEL 2 LOW"],
        [USERMFDV_R10, "CHIP ENG 2"],
        [USERMFDV_R11, "PRI SERVO 2 FAIL"],
        [USERMFDV_R12, "T/R QUAD FAIL"],
        [USERMFDV_R13, "APU FAIL"],
        [USERMFDV_R15, "ENG 2 STARTER ON"],
        [USERMFDV_R20, "STBY INST NOT ARMD"],
        [USERMFDV_R21, "STAB FAIL"],
        [USERMFDV_R22, "CMWS FAIL"],
        [USERMFDV_R23, "FLIR FAIL"],
        [USERMFDV_R24, "MFD BUS ERR"],
        [USERMFDV_R25, "EGI FAIL"]
    ];
};
private _pylonLabels = hct_h60_cas_pylonLabels;

private _setPylonFn = {
    params ["_index", "_enable"];
    private _label  = _pylonLabels getOrDefault [_index, ""];
    private _return = [_vehicle, _index, [0, 1] select _enable, true] call hct_h60_mfd_fnc_setPylonValue;
    if (_return == 2) then {
        hct_h60_cas_cautionsUnacked = hct_h60_cas_cautionsUnacked + 1;
        hct_h60_cas_firstAdvisory = hct_h60_cas_firstAdvisory + 1;
        hct_h60_cas_cautionsLog = [_label] + hct_h60_cas_cautionsLog;
    };
    if (_return == 0) then {
        hct_h60_cas_cautionsLog deleteAt (hct_h60_cas_cautionsLog find _label);
        hct_h60_cas_firstAdvisory = hct_h60_cas_firstAdvisory - 1;
        hct_h60_cas_cautionsUnacked = hct_h60_cas_cautionsUnacked min (count hct_h60_cas_cautionsLog);
    };
    if (_return > -1) then {
        [_vehicle, (_return > 0)] call hct_h60_cas_fnc_updateOverlayList;
    };
};

private _dmg = {[_vehicle, _this] call bmkhs_fnc_damageGet};

// HYD PUMP FAIL: the transfer modules' pressure switches, 2000 psi - on whenever a pump is
// not making pressure, the rotor stopped included
private _pump1Fail = (_vehicle getVariable ["bmkhs_priHydPsi", 0]) < 2000;
private _pump2Fail = (_vehicle getVariable ["bmkhs_utilHydPsi", 0]) < 2000;

// The servo stages' own pressure switches: a stage the backup pump is feeding is not failed
private _backupOn  = _vehicle getVariable ["bmkhs_backupPumpOn", false];
private _stg1Fail  = _pump1Fail && {!_backupOn};
private _stg2Fail  = _pump2Fail && {!_backupOn};

// T/R SERVO 2 ON only counts a pump that should be turning: the accessory drive up, or in flight
//HeliSim on-ground, from the owner - this runs on every crew machine
private _hydExpected = ((getUserMFDValue _vehicle) # USERMFDV_ONGROUND) < 0.5 || {([_vehicle, "ACCESSORY_DRIVE"] call bmkhs_fnc_systemCircuit) >= 0.85};
private _priLow  = _hydExpected && {(_vehicle getVariable ["bmkhs_priHydPsi", 0]) < 1260};

// GEN, HYD PUMP
[USERMFDV_L00, (_vehicle getVariable ["bmkhs_gen1", 0]) < 1] call _setPylonFn;
[USERMFDV_R00, (_vehicle getVariable ["bmkhs_gen2", 0]) < 1] call _setPylonFn;
[USERMFDV_L01, _pump1Fail] call _setPylonFn;
[USERMFDV_R01, _pump2Fail] call _setPylonFn;

// PRI SERVO FAIL
[USERMFDV_L13, _stg1Fail] call _setPylonFn;
[USERMFDV_R11, _stg2Fail] call _setPylonFn;

// FUEL LOW
[USERMFDV_L02, (_vehicle getVariable ["bmkhs_no1TankMass", 0]) < (_vehicle getVariable ["bmkhs_no1TankLow", 0])] call _setPylonFn;
[USERMFDV_R02, (_vehicle getVariable ["bmkhs_no2TankMass", 0]) < (_vehicle getVariable ["bmkhs_no2TankLow", 0])] call _setPylonFn;

// ENG OIL PRESS
(_vehicle getVariable ["bmkhs_engOilPsiLow", [false, false]]) params ["_oil1", "_oil2"];
[USERMFDV_L20, _oil1] call _setPylonFn;
[USERMFDV_L21, _oil2] call _setPylonFn;

// CHIP ENG
(_vehicle getVariable ["bmkhs_engChips", [false, false]]) params ["_chip1", "_chip2"];
[USERMFDV_L10, _chip1] call _setPylonFn;
[USERMFDV_R10, _chip2] call _setPylonFn;

// Main transmission
private _xmsn = "transmission" call _dmg;
[USERMFDV_L11, _xmsn >= 0.75] call _setPylonFn;
[USERMFDV_L12, _xmsn >= 0.5] call _setPylonFn;

// Tail rotor - servo 1 is on the primary system, servo 2 takes over from the utility reservoir
[USERMFDV_L14, _stg1Fail] call _setPylonFn;
private _tailDrive = selectMax (["intermediateGearbox", "tailRotorGearbox", "tailRotor"] apply {_x call _dmg});
[USERMFDV_R12, _tailDrive >= 0.85] call _setPylonFn;

if (_priLow && {(_vehicle getVariable ["bmkhs_utilLevel_pct", 0]) >= 0.1}) then {
    [_vehicle, "T/R SERVO 2 ON", {}, false, false] call hct_h60_cas_fnc_registerCautionAdvisory;
} else {
    [_vehicle, "T/R SERVO 2 ON"] call hct_h60_cas_fnc_removeCautionAdvisory;
};

// APU
private _apuFail = ("apu" call _dmg) > 0.85
    || {(_vehicle getVariable ["bmkhs_apuBtnOn", false]) && {!(_vehicle getVariable ["bmkhs_apuFuelAvail", false])
        || {!(_vehicle getVariable ["bmkhs_accHydPsiStartOk", true])}}};
[USERMFDV_R13, _apuFail] call _setPylonFn;

// STAB
[USERMFDV_R21, ("stabilator" call _dmg) >= 0.85] call _setPylonFn;

// STARTER
(_vehicle getVariable ["bmkhs_engState", ["OFF", "OFF"]]) params ["_eng1", "_eng2"];
[USERMFDV_L15, _eng1 == "STARTING"] call _setPylonFn;
[USERMFDV_R15, _eng2 == "STARTING"] call _setPylonFn;

// STBY INST
[USERMFDV_R20, (_vehicle getVariable ["bmkhs_stbyInstIdx", 0]) != 1] call _setPylonFn;

// Airframe and mission equipment - no HeliSim system
[USERMFDV_R25, (_vehicle getHitPointDamage "EgiComp") > 0.5] call _setPylonFn;
[USERMFDV_R23, (_vehicle getHitPointDamage "FlirHit") > 0.5] call _setPylonFn;
[USERMFDV_R22, (_vehicle getHitPointDamage "hitRWR") > 0.5] call _setPylonFn;
private _mfd = 0;
{_mfd = _mfd + (_vehicle getHitPointDamage _x)} forEach ["MFD1", "MFD2", "MFD3", "MFD4"];
[USERMFDV_R24, _mfd > 0.2] call _setPylonFn;
// The stations have no caution line: only their red crosses on the FLIR weapons page
{
    _x params ["_slot", "_hitPoint", "_limit"];
    private _hang = parseNumber ((_vehicle getHitPointDamage _hitPoint) > _limit);
    if (((getUserMFDValue _vehicle) # _slot) != _hang) then { _vehicle setUserMFDValue [_slot, _hang] };
} forEach [[USERMFDV_STNHANGL, "WingStoreL", 0.3], [USERMFDV_STNHANGR, "WingStoreR", 0.7]];
