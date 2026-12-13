#include "script_component.hpp"
/*
 * hct_h60_cas_fnc_syncCautions
 *
 * Every crew machine: takes the cautions the aircraft's owner published
 * (fnc_publishCautions) and shows them here - the EICAS boxes, the ND / TAC caution pop-up,
 * the MASTER CAUTION capsules, and the advisories only the owner can work out.
 *
 * Arguments:
 * 0: The helicopter this player is in <OBJECT>
 * 1: The published state, [revision, cautions, advisories] <ARRAY>
 */

params ["_vehicle", "_state"];
_state params ["_revision", "_cautions", "_advisories"];

// What this machine shows now. An older or equal revision is old news
private _shown = _vehicle getVariable ["hct_h60_cas_shown", [-1, [], []]];
if (_revision <= (_shown # 0)) exitWith {};
_vehicle setVariable ["hct_h60_cas_shown", _state];

private _before        = (_shown # 1) apply {[_x # 2, _x # 1]};   // [text, sequence]
private _unackedBefore = {(_x # 0) == 2} count (_shown # 1);
private _unacked       = {(_x # 0) == 2} count _cautions;
private _hasNew        = (_cautions findIf {(_x # 0) == 2 && {!([_x # 2, _x # 1] in _before)}}) > -1;

// The pop-up's list: the cautions, newest first, ahead of what fnc_registerCautionAdvisory put there
if (isNil "hct_h60_cas_cautionsLog") then { hct_h60_cas_cautionsLog = [] };
private _newestFirst = _cautions apply {[_x # 1, _x # 2]};   // [sequence, text]
_newestFirst sort false;
hct_h60_cas_cautionsLog = (_newestFirst apply {_x # 1}) + (hct_h60_cas_cautionsLog - ((_shown # 1) apply {_x # 2}));
hct_h60_cas_firstAdvisory   = count _cautions;
hct_h60_cas_cautionsUnacked = _unacked;

if (_hasNew) then {
    // The newest cautions are on the first page of the overflow box
    (_vehicle getVariable ["hct_h60_cas_pages", [0, 0]]) set [1, 0];
    _vehicle animate ["CautionMasterCaution", 1];
} else {
    if (_unackedBefore > 0 && {_unacked == 0}) then { _vehicle animate ["CautionMasterCaution", 0] };
};

// The owner's advisories (the LL lines of fnc_updateCautions' table): put up the ones that
// came, take down the ones this machine put up that did not
private _mine = _vehicle getVariable ["hct_h60_cas_ownerAdvisoriesShown", []];
{ [_vehicle, _x] call hct_h60_cas_fnc_removeCautionAdvisory } forEach (_mine - _advisories);
{ [_vehicle, _x, {}, false, false] call hct_h60_cas_fnc_registerCautionAdvisory } forEach _advisories;
_vehicle setVariable ["hct_h60_cas_ownerAdvisoriesShown", +_advisories];

[_vehicle, _hasNew] call hct_h60_cas_fnc_updateOverlayList;
[_vehicle] call hct_h60_cas_fnc_drawBoxes;
