#include "script_component.hpp"
/*
 * hct_h60_cas_fnc_updateOverlayList
 *
 * Writes the CAS window that pops up on the ND and TAC pages (TM 1-1520-280-10, 2-84 b):
 * the cautions at the top, then the advisories, the newest first in each group. It reads
 * what the EICAS boxes read - the cautions the aircraft's owner published, as this machine
 * last took them (fnc_syncCautions), and this machine's advisories
 * (fnc_registerCautionAdvisory) - and shows the first six. Draws on this machine only.
 *
 * Arguments:
 * 0: The helicopter <OBJECT>
 * 1: true opens the window, for a new message; false only refreshes it if it is open <BOOL>
 * 2: true closes the window - the Hide CAS Display key <BOOL>
 */
params ["_vehicle", ["_canOpen", false], ["_hide", false]];

private _values = getUserMFDValue _vehicle;
private _writeValue = {
    params ["_slot", "_value"];
    if ((_values param [_slot, 0]) != _value) then { _vehicle setUserMFDValue [_slot, _value] };
};

if (_hide) exitWith { [USERMFDV_CAS, 0] call _writeValue };

// Cautions as [state, sequence, text, box, time]: sorted descending this is unacknowledged
// (state 2) first, and the newest first within each - as in the EICAS boxes
private _cautions = +((_vehicle getVariable ["hct_h60_cas_shown", [-1, [], []]]) # 1);
_cautions sort false;
// The advisories: the list is oldest first
private _advisories = (_vehicle getVariable ["hct_cas_list", []]) apply {_x # 0};
reverse _advisories;

private _lines = (_cautions apply {_x # 2}) + _advisories;
if (_lines isEqualTo []) exitWith { [USERMFDV_CAS, 0] call _writeValue };

private _texts = getUserMFDText _vehicle;
for "_i" from 0 to 5 do {
    private _text = _lines param [_i, ""];
    if ((_texts param [USERMFDT_OVERLAY1 + _i, ""]) isNotEqualTo _text) then {
        _vehicle setUserMFDText [USERMFDT_OVERLAY1 + _i, _text];
    };
};

// How many lines from the top are cautions (yellow; the rest are white), and the window
// itself: 0 closed, otherwise 1 + how many lines from the top are unacknowledged
[USERMFDV_ADVISORIES, count _cautions] call _writeValue;
if (_canOpen || {(_values param [USERMFDV_CAS, 0]) != 0}) then {
    [USERMFDV_CAS, 1 + ({(_x # 0) == 2} count _cautions)] call _writeValue;
};
