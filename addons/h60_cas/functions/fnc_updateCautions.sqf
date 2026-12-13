#include "script_component.hpp"
/*
 * hct_h60_cas_fnc_updateCautions
 *
 * Works out which cautions are active, from HeliSim and the aircraft's damage, on the
 * aircraft's owner. The EICAS boxes are drawn from the result by fnc_drawBoxes.
 *
 * params (array)[(object) vehicle]
 */

params ["_vehicle"];
if (!local _vehicle || missionNamespace getVariable ["hct_h60_mfd_eicas_testing", false]) exitWith {};

// Which box each caution belongs to, from the box assignment chart Riverman supplied
// (2026-12-13): generators and hydraulic pumps in the upper boxes by side; engine 1, its
// primary servo and the tail rotor cautions middle left; engine 2, its primary servo, the
// main transmission and the APU middle right; fuel lower centre; the rest lower right.
// A box that is full passes its oldest to the lower right box - fnc_drawBoxes.
if (isNil "hct_h60_cas_cautionBoxes") then {
    hct_h60_cas_cautionBoxes = createHashMapFromArray [
        ["GEN 1 FAIL", "UL"],
        ["HYD PUMP 1 FAIL", "UL"],
        ["GEN 2 FAIL", "UR"],
        ["HYD PUMP 2 FAIL", "UR"],
        ["CHIP ENG 1", "ML"],
        ["ENG 1 OIL PRESS", "ML"],
        ["ENG 1 STARTER ON", "ML"],
        ["PRI SERVO 1 FAIL", "ML"],
        ["T/R SERVO 1 FAIL", "ML"],
        ["T/R QUAD FAIL", "ML"],
        ["CHIP ENG 2", "MR"],
        ["ENG 2 OIL PRESS", "MR"],
        ["ENG 2 STARTER ON", "MR"],
        ["PRI SERVO 2 FAIL", "MR"],
        ["CHIP MAIN MDL SUMP", "MR"],
        ["MAIN XMSN PRESS", "MR"],
        ["APU FAIL", "MR"],
        ["FUEL 1 LOW", "LC"],
        ["FUEL 2 LOW", "LC"],
        ["STBY INST NOT ARMD", "LR"],
        ["STAB MANUAL MODE", "LR"],
        ["CMWS FAIL", "LR"]
    ];
};

// This aircraft's cautions, by text: [state, sequence, text, box, time]. State 2 is
// unacknowledged, 1 acknowledged (fnc_setMasterCaution), 0 not active. The sequence orders
// them by arrival; the time is when it came on, for the two seconds before it can be
// acknowledged.
private _cautions = _vehicle getVariable "hct_h60_cas_cautions";
if (isNil "_cautions") then {
    _cautions = createHashMap;
    _vehicle setVariable ["hct_h60_cas_cautions", _cautions];
};
private _changed = false;

private _setCaution = {
    params ["_text", "_enable"];
    private _entry = _cautions getOrDefault [_text, [0, 0, _text, hct_h60_cas_cautionBoxes getOrDefault [_text, "LR"], 0], true];
    if (_enable isEqualTo ((_entry # 0) > 0)) exitWith {};
    _changed = true;
    if (_enable) then {
        hct_h60_cas_sequence = (missionNamespace getVariable ["hct_h60_cas_sequence", 0]) + 1;
        _entry set [0, 2];
        _entry set [1, hct_h60_cas_sequence];
        _entry set [4, CBA_missionTime];
        // The newest cautions are on the first page
        (_vehicle getVariable ["hct_h60_cas_pages", [0, 0]]) set [1, 0];
        [_vehicle] call hct_h60_cas_fnc_setMasterCaution;
        hct_h60_cas_cautionsUnacked = hct_h60_cas_cautionsUnacked + 1;
        hct_h60_cas_firstAdvisory = hct_h60_cas_firstAdvisory + 1;
        hct_h60_cas_cautionsLog = [_text] + hct_h60_cas_cautionsLog;
    } else {
        _entry set [0, 0];
        private _logIndex = hct_h60_cas_cautionsLog find _text;
        if (_logIndex > -1) then { hct_h60_cas_cautionsLog deleteAt _logIndex };
        hct_h60_cas_firstAdvisory = (hct_h60_cas_firstAdvisory - 1) max 0;
        hct_h60_cas_cautionsUnacked = hct_h60_cas_cautionsUnacked min (count hct_h60_cas_cautionsLog);
    };
    [_vehicle, _enable] call hct_h60_cas_fnc_updateOverlayList;
};

// A failure other MFD pages read, in its own slot
private _setFlag = {
    params ["_slot", "_on"];
    private _value = parseNumber _on;
    if (((getUserMFDValue _vehicle) # _slot) != _value) then { _vehicle setUserMFDValue [_slot, _value] };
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
["GEN 1 FAIL", (_vehicle getVariable ["bmkhs_gen1", 0]) < 1] call _setCaution;
["GEN 2 FAIL", (_vehicle getVariable ["bmkhs_gen2", 0]) < 1] call _setCaution;
["HYD PUMP 1 FAIL", _pump1Fail] call _setCaution;
["HYD PUMP 2 FAIL", _pump2Fail] call _setCaution;

// PRI SERVO FAIL
["PRI SERVO 1 FAIL", _stg1Fail] call _setCaution;
["PRI SERVO 2 FAIL", _stg2Fail] call _setCaution;

// FUEL LOW
["FUEL 1 LOW", (_vehicle getVariable ["bmkhs_no1TankMass", 0]) < (_vehicle getVariable ["bmkhs_no1TankLow", 0])] call _setCaution;
["FUEL 2 LOW", (_vehicle getVariable ["bmkhs_no2TankMass", 0]) < (_vehicle getVariable ["bmkhs_no2TankLow", 0])] call _setCaution;

// ENG OIL PRESS
(_vehicle getVariable ["bmkhs_engOilPsiLow", [false, false]]) params ["_oil1", "_oil2"];
["ENG 1 OIL PRESS", _oil1] call _setCaution;
["ENG 2 OIL PRESS", _oil2] call _setCaution;

// CHIP ENG
(_vehicle getVariable ["bmkhs_engChips", [false, false]]) params ["_chip1", "_chip2"];
["CHIP ENG 1", _chip1] call _setCaution;
["CHIP ENG 2", _chip2] call _setCaution;

// Main transmission
private _xmsn = "transmission" call _dmg;
["CHIP MAIN MDL SUMP", _xmsn >= 0.75] call _setCaution;
["MAIN XMSN PRESS", _xmsn >= 0.5] call _setCaution;

// Tail rotor - servo 1 is on the primary system, servo 2 takes over from the utility reservoir
["T/R SERVO 1 FAIL", _stg1Fail] call _setCaution;
private _tailDrive = selectMax (["intermediateGearbox", "tailRotorGearbox", "tailRotor"] apply {_x call _dmg});
["T/R QUAD FAIL", _tailDrive >= 0.85] call _setCaution;

if (_priLow && {(_vehicle getVariable ["bmkhs_utilLevel_pct", 0]) >= 0.1}) then {
    [_vehicle, "T/R SERVO 2 ON", {}, false, false] call hct_h60_cas_fnc_registerCautionAdvisory;
} else {
    [_vehicle, "T/R SERVO 2 ON"] call hct_h60_cas_fnc_removeCautionAdvisory;
};

// APU
private _apuFail = ("apu" call _dmg) > 0.85
    || {(_vehicle getVariable ["bmkhs_apuBtnOn", false]) && {!(_vehicle getVariable ["bmkhs_apuFuelAvail", false])
        || {!(_vehicle getVariable ["bmkhs_accHydPsiStartOk", true])}}};
["APU FAIL", _apuFail] call _setCaution;

// Stabilator: HeliSim stops scheduling it at 0.85 damage and leaves it where it was, which is
// the automatic mode lost - STAB MANUAL MODE. Lighter damage is the STAB DEGRADED advisory.
private _stabDmg = "stabilator" call _dmg;
["STAB MANUAL MODE", _stabDmg >= 0.85] call _setCaution;
if (_stabDmg >= 0.5 && {_stabDmg < 0.85}) then {
    [_vehicle, "STAB DEGRADED", {}, false, false] call hct_h60_cas_fnc_registerCautionAdvisory;
} else {
    [_vehicle, "STAB DEGRADED"] call hct_h60_cas_fnc_removeCautionAdvisory;
};

// STARTER
(_vehicle getVariable ["bmkhs_engState", ["OFF", "OFF"]]) params ["_eng1", "_eng2"];
["ENG 1 STARTER ON", _eng1 == "STARTING"] call _setCaution;
["ENG 2 STARTER ON", _eng2 == "STARTING"] call _setCaution;

// STBY INST
["STBY INST NOT ARMD", (_vehicle getVariable ["bmkhs_stbyInstIdx", 0]) != 1] call _setCaution;

// Mission equipment - no HeliSim system. A failed FLIR has no caution: its page shows it
private _cmwsFail = (_vehicle getHitPointDamage "hitRWR") > 0.5;
["CMWS FAIL", _cmwsFail] call _setCaution;
[USERMFDV_CMWSFAIL, _cmwsFail] call _setFlag;
[USERMFDV_FLIRFAIL, (_vehicle getHitPointDamage "FlirHit") > 0.5] call _setFlag;
// The stations have no caution: only their red crosses on the FLIR weapons page
[USERMFDV_STNHANGL, (_vehicle getHitPointDamage "WingStoreL") > 0.3] call _setFlag;
[USERMFDV_STNHANGR, (_vehicle getHitPointDamage "WingStoreR") > 0.7] call _setFlag;

if (_changed) then { [_vehicle] call hct_h60_cas_fnc_drawBoxes };
