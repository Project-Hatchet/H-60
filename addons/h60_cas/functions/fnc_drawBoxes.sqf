#include "script_component.hpp"
/*
 * hct_h60_cas_fnc_drawBoxes
 *
 * Writes the seven EICAS caution / advisory boxes (TM 1-1520-280-10, 2-79) from what is
 * active now. Called whenever a caution or an advisory comes, goes or is acknowledged.
 *
 * Cautions are the ones the aircraft's owner published, as this machine last took them
 * (fnc_syncCautions), each with the box it belongs to. A box lists its newest caution first. What does not fit moves to the
 * lower right box, the overflow box, which also has cautions of its own. Unacknowledged
 * cautions sort above acknowledged ones, so each box needs one value for its yellow bars:
 * how many lines from the top are unacknowledged.
 *
 * Advisories come from the vehicle's hct_cas_list (fnc_registerCautionAdvisory) and all go
 * to the lower left box, newest first.
 *
 * The two lower boxes have pages of six lines, turned by fnc_pageBox. With more than one
 * page a box shows its paging arrows and "PAGE n OF N" under it.
 *
 * Draws on this machine only.
 *
 * Arguments:
 * 0: The helicopter <OBJECT>
 */
params ["_vehicle"];

// fnc_testBoxes owns the boxes while its test text is up
if (missionNamespace getVariable ["hct_h60_cas_boxTest", false]) exitWith {};

private _texts  = getUserMFDText _vehicle;
private _values = getUserMFDValue _vehicle;

// Writes one box: its lines from _entries (text only), blanks the rest. The slots are read
// with a default: on a crew machine that has written none yet the lists come back empty
private _writeLines = {
    params ["_firstSlot", "_lines", "_shown"];
    for "_i" from 0 to (_lines - 1) do {
        private _text = _shown param [_i, ""];
        if ((_texts param [_firstSlot + _i, ""]) isNotEqualTo _text) then {
            _vehicle setUserMFDText [_firstSlot + _i, _text];
        };
    };
};
private _writeValue = {
    params ["_slot", "_value"];
    if ((_values param [_slot, 0]) != _value) then { _vehicle setUserMFDValue [_slot, _value] };
};

// Active cautions as [state, sequence, text, box, time]: sorted descending this is
// unacknowledged (state 2) before acknowledged (1), and the newest first within each
private _active = +((_vehicle getVariable ["hct_h60_cas_shown", [-1, [], []]]) # 1);
_active sort false;

private _writeCautionBox = {
    params ["_entries", "_firstSlot", "_lines", "_countSlot"];
    private _shown = _entries select [0, _lines];
    [_firstSlot, _lines, _shown apply {_x # 2}] call _writeLines;
    [_countSlot, {(_x # 0) == 2} count _shown] call _writeValue;
};

private _overflow = _active select {(_x # 3) == "LR"};
{
    _x params ["_box", "_firstSlot", "_lines", "_countSlot"];
    private _mine = _active select {(_x # 3) == _box};
    [_mine, _firstSlot, _lines, _countSlot] call _writeCautionBox;
    _overflow append (_mine select [_lines]);
} forEach [
    ["UL", USERMFDT_BOXUL1, 3, USERMFDV_BOXUL],
    ["UR", USERMFDT_BOXUR1, 3, USERMFDV_BOXUR],
    ["ML", USERMFDT_BOXML1, 6, USERMFDV_BOXML],
    ["MR", USERMFDT_BOXMR1, 6, USERMFDV_BOXMR],
    ["LC", USERMFDT_BOXLC1, 2, USERMFDV_BOXLC]
];
_overflow sort false;

// The advisories: the list is oldest first
private _advisories = (_vehicle getVariable ["hct_cas_list", []]) apply {_x # 0};
reverse _advisories;

// The two lower boxes, a page at a time. [lower left page, lower right page], first page 0
private _pages = _vehicle getVariable ["hct_h60_cas_pages", [0, 0]];
private _pageOf = {
    params ["_index", "_entries", "_readoutSlot", "_pagingSlot"];
    private _pageCount = (ceil ((count _entries) / 6)) max 1;
    private _page = ((_pages # _index) max 0) min (_pageCount - 1);
    _pages set [_index, _page];
    private _paging = _pageCount > 1;
    [_readoutSlot, 1, [["", format ["PAGE %1 OF %2", _page + 1, _pageCount]] select _paging]] call _writeLines;
    [_pagingSlot, parseNumber _paging] call _writeValue;
    _entries select [_page * 6, 6]
};
[USERMFDT_BOXLL1, 6, [0, _advisories, USERMFDT_BOXLLPAGE, USERMFDV_BOXLLPAGING] call _pageOf] call _writeLines;
[[1, _overflow, USERMFDT_BOXLRPAGE, USERMFDV_BOXLRPAGING] call _pageOf, USERMFDT_BOXLR1, 6, USERMFDV_BOXLR] call _writeCautionBox;
_vehicle setVariable ["hct_h60_cas_pages", _pages];
