#include "script_component.hpp"
/*
 * hct_h60_cas_fnc_updateCautions
 *
 * Works out which cautions are active, from HeliSim and the aircraft's damage, on the
 * aircraft's owner - HeliSim's state is complete only there. The result is published on the
 * aircraft (fnc_publishCautions) and every crew machine shows it (fnc_syncCautions).
 *
 * The cautions are one table, below: a line each, with its text, its EICAS box and whether
 * it is on. To add one, add its line.
 *
 * params (array)[(object) vehicle]
 */

params ["_vehicle"];
if (!local _vehicle) exitWith {};

// ---------------------------------------------------------------------------------------
// What the table reads
// ---------------------------------------------------------------------------------------
private _get = {_vehicle getVariable _this};
private _dmg = {[_vehicle, _this] call bmkhs_fnc_damageGet};

// HYD PUMP FAIL: the transfer modules' pressure switches, 2000 psi - on whenever a pump is
// not making pressure, the rotor stopped included
private _pump1Fail = (["bmkhs_priHydPsi", 0] call _get) < 2000;
private _pump2Fail = (["bmkhs_utilHydPsi", 0] call _get) < 2000;

// The servo stages' own pressure switches: a stage the backup pump is feeding is not failed
private _backupOn = ["bmkhs_backupPumpOn", false] call _get;
private _stg1Fail = _pump1Fail && {!_backupOn};
private _stg2Fail = _pump2Fail && {!_backupOn};

// T/R SERVO 2 ON only counts a pump that should be turning: the accessory drive up, or in
// flight (HeliSim's on-ground). Servo 2 takes over from the utility reservoir
private _hydExpected = ((getUserMFDValue _vehicle) # USERMFDV_ONGROUND) < 0.5 || {([_vehicle, "ACCESSORY_DRIVE"] call bmkhs_fnc_systemCircuit) >= 0.85};
private _servo2On = _hydExpected && {(["bmkhs_priHydPsi", 0] call _get) < 1260} && {(["bmkhs_utilLevel_pct", 0] call _get) >= 0.1};

(["bmkhs_engOilPsiLow", [false, false]] call _get) params ["_oil1", "_oil2"];
(["bmkhs_engChips", [false, false]] call _get) params ["_chip1", "_chip2"];
(["bmkhs_engState", ["OFF", "OFF"]] call _get) params ["_eng1", "_eng2"];

private _xmsn      = "transmission" call _dmg;
private _tailDrive = selectMax (["intermediateGearbox", "tailRotorGearbox", "tailRotor"] apply {_x call _dmg});

// A start the APU cannot make: no fuel, or the accumulator could not turn it (fn_updateBackupPump)
private _apuFail = ("apu" call _dmg) > 0.85
    || {(["bmkhs_apuBtnOn", false] call _get) && {!(["bmkhs_apuFuelAvail", false] call _get)
        || {!(["bmkhs_accHydPsiStartOk", true] call _get)}}};

// HeliSim stops scheduling the stabilator at 0.85 damage and leaves it where it was, which
// is the automatic mode lost. Lighter damage is the advisory
private _stabDmg = "stabilator" call _dmg;

// ---------------------------------------------------------------------------------------
// The table: [text, box, on]
//
// The boxes are from the box assignment chart Riverman supplied (2026-12-13): UL / UR upper
// left and right, ML / MR middle left and right, LC lower centre, LR lower right. A box that
// is full passes its oldest to the lower right box (fnc_drawBoxes). LL is the advisory box:
// a line there is an advisory only the owner can work out, and travels with the cautions.
// The other advisories are fnc_updateAdvisories'.
// ---------------------------------------------------------------------------------------
private _table = [
    // Generators and hydraulic pumps, by side
    ["GEN 1 FAIL",         "UL", (["bmkhs_gen1", 0] call _get) < 1],
    ["HYD PUMP 1 FAIL",    "UL", _pump1Fail],
    ["GEN 2 FAIL",         "UR", (["bmkhs_gen2", 0] call _get) < 1],
    ["HYD PUMP 2 FAIL",    "UR", _pump2Fail],

    // Engine 1, its primary servo stage and the tail rotor
    ["CHIP ENG 1",         "ML", _chip1],
    ["ENG 1 OIL PRESS",    "ML", _oil1],
    ["ENG 1 STARTER ON",   "ML", _eng1 == "STARTING"],
    ["PRI SERVO 1 FAIL",   "ML", _stg1Fail],
    ["T/R SERVO 1 FAIL",   "ML", _stg1Fail],
    ["T/R QUAD FAIL",      "ML", _tailDrive >= 0.85],

    // Engine 2, its primary servo stage, the main transmission and the APU
    ["CHIP ENG 2",         "MR", _chip2],
    ["ENG 2 OIL PRESS",    "MR", _oil2],
    ["ENG 2 STARTER ON",   "MR", _eng2 == "STARTING"],
    ["PRI SERVO 2 FAIL",   "MR", _stg2Fail],
    ["CHIP MAIN MDL SUMP", "MR", _xmsn >= 0.75],
    ["MAIN XMSN PRESS",    "MR", _xmsn >= 0.5],
    ["APU FAIL",           "MR", _apuFail],

    // Fuel
    ["FUEL 1 LOW",         "LC", (["bmkhs_no1TankMass", 0] call _get) < (["bmkhs_no1TankLow", 0] call _get)],
    ["FUEL 2 LOW",         "LC", (["bmkhs_no2TankMass", 0] call _get) < (["bmkhs_no2TankLow", 0] call _get)],

    // The rest. CMWS has no HeliSim system: it is the aircraft's own damage
    ["STBY INST NOT ARMD", "LR", (["bmkhs_stbyInstIdx", 0] call _get) != 1],
    ["STAB MANUAL MODE",   "LR", _stabDmg >= 0.85],
    ["CMWS FAIL",          "LR", (_vehicle getHitPointDamage "hitRWR") > 0.5],

    // Advisories
    ["T/R SERVO 2 ON",     "LL", _servo2On],
    ["STAB DEGRADED",      "LL", _stabDmg >= 0.5 && {_stabDmg < 0.85}]
];

// ---------------------------------------------------------------------------------------
// This aircraft's cautions, by text: [state, sequence, text, box, time]. State 2 is
// unacknowledged, 1 acknowledged (fnc_ackCautions), 0 not active. The sequence orders them
// by arrival; the time is when it came on, for the two seconds before it can be
// acknowledged.
//
// They are this machine's while it owns the aircraft. On taking the aircraft over - a new
// pilot, or the same one getting back in - they start from what the last owner published, so
// an acknowledged caution stays acknowledged.
// ---------------------------------------------------------------------------------------
private _cautions = _vehicle getVariable "hct_h60_cas_cautions";
if (isNil "_cautions" || {!(_vehicle getVariable ["hct_h60_cas_authority", false])}) then {
    _cautions = createHashMap;
    private _sequence = missionNamespace getVariable ["hct_h60_cas_sequence", 0];
    {
        _cautions set [_x # 2, +_x];
        _sequence = _sequence max (_x # 1);
    } forEach ((_vehicle getVariable ["hct_h60_cas_published", [0, [], []]]) # 1);
    hct_h60_cas_sequence = _sequence;
    _vehicle setVariable ["hct_h60_cas_cautions", _cautions];
    _vehicle setVariable ["hct_h60_cas_authority", true];
};

private _ownerAdvisories = [];
{
    _x params ["_text", "_box", "_on"];
    if (_box == "LL") then {
        if (_on) then { _ownerAdvisories pushBack _text };
    } else {
        private _entry = _cautions getOrDefault [_text, [0, 0, _text, _box, 0], true];
        if (_on isNotEqualTo ((_entry # 0) > 0)) then {
            if (_on) then {
                hct_h60_cas_sequence = (missionNamespace getVariable ["hct_h60_cas_sequence", 0]) + 1;
                _entry set [0, 2];
                _entry set [1, hct_h60_cas_sequence];
                _entry set [4, CBA_missionTime];
            } else {
                _entry set [0, 0];
            };
        };
    };
} forEach _table;

_vehicle setVariable ["hct_h60_cas_ownerAdvisories", _ownerAdvisories];
[_vehicle] call hct_h60_cas_fnc_publishCautions;
