/*
 * hct_h60_cas_fnc_pageBox
 *
 * Turns one of the two lower EICAS boxes to its next or previous page - the bezel paging
 * keys (TM 1-1520-280-10, 2-79 b). The page is kept on the aircraft, for this machine only;
 * fnc_drawBoxes keeps it inside the pages there are.
 *
 * Arguments:
 * 0: The helicopter <OBJECT>
 * 1: "LL" the advisories (lower left box), "LR" the cautions (lower right box) <STRING>
 * 2: 1 the next page, -1 the one before <NUMBER>
 *
 * Example:
 * [hct_vehicle, "LR", 1] call hct_h60_cas_fnc_pageBox
 */
params ["_vehicle", "_box", "_step"];

// [lower left page, lower right page], the first page is 0
private _pages = _vehicle getVariable ["hct_h60_cas_pages", [0, 0]];
private _index = ["LL", "LR"] find _box;
if (_index < 0) exitWith {};

_pages set [_index, ((_pages # _index) + _step) max 0];
_vehicle setVariable ["hct_h60_cas_pages", _pages];
[_vehicle] call hct_h60_cas_fnc_drawBoxes;
