/*
 * hct_h60_cas_fnc_setMasterCaution
 *
 * Lights the MASTER CAUTION capsules, or acknowledges the cautions. The cautions belong to
 * the aircraft's owner, so an acknowledgement from any seat is sent there (fnc_ackCautions).
 *
 * Arguments:
 * 0: The helicopter <OBJECT>
 * 1: true lights the capsules; false acknowledges every caution that has been up for two
 *    seconds, and puts the capsules out if that was all of them <BOOL>
 * 2: With 1 false: forget every caution instead, so those still active come back as new <BOOL>
 */
params ["_vehicle", ["_on", true], ["_reset", false]];

if (_on) exitWith {
    _vehicle animate ["CautionMasterCaution", 1];
};

// Runs here and now when the aircraft is ours
["hct_h60_cas_ack", [_vehicle, _reset], _vehicle] call CBA_fnc_targetEvent;
