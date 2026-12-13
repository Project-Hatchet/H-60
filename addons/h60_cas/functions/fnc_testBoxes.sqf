#include "script_component.hpp"
/*
 * hct_h60_cas_fnc_testBoxes
 *
 * Development aid: fills the seven EICAS caution / advisory boxes with test text, to check
 * their layout against the manual's figure. Nothing calls it; run it from the debug console
 * while sitting in the aircraft. It only draws on this machine.
 *
 * While the test is up fnc_drawBoxes leaves the boxes alone; mode 0 hands them back.
 *
 * Arguments:
 * 0: The helicopter <OBJECT>
 * 1: 0 clear the boxes, 1 every caution acknowledged (yellow text, no paging), 2 every caution
 *    unacknowledged (black on yellow) with paging arrows and the CAS flag <NUMBER>
 *
 * Example:
 * [vehicle player, 2] call hct_h60_cas_fnc_testBoxes
 */
params ["_vehicle", ["_mode", 2]];

private _on   = _mode > 0;
hct_h60_cas_boxTest = _on;
private _line = ["", "XXXXXXXXXXXXXXXXXX"] select _on;

for "_i" from USERMFDT_BOXUL1 to USERMFDT_BOXLR6 do { _vehicle setUserMFDText [_i, _line] };
private _page = ["", "PAGE 2 OF 3"] select (_mode > 1);
_vehicle setUserMFDText [USERMFDT_BOXLLPAGE, _page];
_vehicle setUserMFDText [USERMFDT_BOXLRPAGE, _page];

// Six is the longest box, so it covers every line of every box
private _unacked = [0, 6] select (_mode > 1);
for "_i" from USERMFDV_BOXUL to USERMFDV_BOXLR do { _vehicle setUserMFDValue [_i, _unacked] };
_vehicle setUserMFDValue [USERMFDV_BOXLLPAGING, parseNumber (_mode > 1)];
_vehicle setUserMFDValue [USERMFDV_BOXLRPAGING, parseNumber (_mode > 1)];
_vehicle setUserMFDValue [USERMFDV_CASFLAG, parseNumber (_mode > 1)];

if (!_on) then { [_vehicle] call hct_h60_cas_fnc_drawBoxes };
