/*
 * hct_h60_cas_fnc_publishCautions
 *
 * The aircraft's owner hands its cautions to the crew: the active ones go on the aircraft as
 * hct_h60_cas_published, for everyone and for whoever joins later, and the players aboard
 * are told at once. Sent only when something changed.
 *
 * The published state is [revision, cautions, advisories]:
 *   revision   - counts up with every change, so a machine never goes back to an older state
 *   cautions   - the active ones, each [state, sequence, text, box, time] (fnc_updateCautions)
 *   advisories - the advisories only the owner can work out, as their texts
 *
 * Arguments:
 * 0: The helicopter, local here <OBJECT>
 */
params ["_vehicle"];

private _cautions = +((values (_vehicle getVariable ["hct_h60_cas_cautions", createHashMap])) select {(_x # 0) > 0});
_cautions sort false;
private _advisories = +(_vehicle getVariable ["hct_h60_cas_ownerAdvisories", []]);

private _published = _vehicle getVariable ["hct_h60_cas_published", [0, [], []]];
if ((_published select [1, 2]) isEqualTo [_cautions, _advisories]) exitWith {};

private _state = [(_published # 0) + 1, _cautions, _advisories];
_vehicle setVariable ["hct_h60_cas_published", _state, true];

if (hasInterface && {_vehicle isEqualTo (vehicle player)}) then {
    [_vehicle, _state] call hct_h60_cas_fnc_syncCautions;
};
// The variable alone would reach the others within the second (fnc_perSecond); the event
// brings it now
private _others = (crew _vehicle) select {isPlayer _x && {!local _x}};
if (_others isNotEqualTo []) then {
    ["hct_h60_cas_cautionsChanged", [_vehicle, _state], _others] call CBA_fnc_targetEvent;
};
