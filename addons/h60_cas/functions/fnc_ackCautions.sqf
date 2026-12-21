/*
 * hct_h60_cas_fnc_ackCautions
 *
 * The aircraft's owner: a MASTER CAUTION capsule was pressed, from any seat
 * (fnc_setMasterCaution sends it here). Acknowledges every caution that has been up for two
 * seconds (TM 1-1520-280-10, 2-79 c); a newer one stays as it is, with the capsules lit,
 * until the next press. The crew gets the result from fnc_publishCautions.
 *
 * Arguments:
 * 0: The helicopter <OBJECT>
 * 1: Forget every caution instead, so those still active come back as new <BOOL>
 */

#define ACK_AFTER_SEC 2

params ["_vehicle", ["_reset", false]];
if (!local _vehicle) exitWith {};

// An owner that is not working the cautions out (fnc_updateCautions) has none to acknowledge
if !(_vehicle getVariable ["hct_h60_cas_authority", false]) exitWith {
    _vehicle animate ["CautionMasterCaution", 0];
};

// Each caution is [state, sequence, text, box, time]. State 2 is unacknowledged,
// 1 acknowledged, 0 not active
private _cautions = values (_vehicle getVariable ["hct_h60_cas_cautions", createHashMap]);
private _tooNew = 0;
if (_reset) then {
    { _x set [0, 0] } forEach _cautions;
} else {
    {
        if ((_x # 0) == 2) then {
            if ((CBA_missionTime - (_x # 4)) >= ACK_AFTER_SEC) then { _x set [0, 1] } else { _tooNew = _tooNew + 1 };
        };
    } forEach _cautions;
};

// Also puts out capsules lit by something that is not an EICAS caution
_vehicle animate ["CautionMasterCaution", parseNumber (_tooNew > 0)];
[_vehicle] call hct_h60_cas_fnc_publishCautions;
