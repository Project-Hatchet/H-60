#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_getCmwsLines
 *
 * The FMS CMWS CONTROL page: [chaff left, flares left, SAFE or "", ARM or "", mode].
 *
 * params [(object) vehicle]
 */

params ["_vehicle"];

private _isSafe = _vehicle getVariable ["hct_h60_weapons_cmws_isSafe", true];
private _hasCmws = getNumber (configOf _vehicle >> "incomingMissileDetectionSystem") > 0;

(["CHAFF", "FLARE"] apply {
	private _count = [_vehicle, _x] call hct_h60_weapons_fnc_getCmCount;
	if (_count < 0) then {"NOT INST"} else {str _count}
}) + [
	["", ":SAFE"] select _isSafe,
	[":ARM", ""] select _isSafe,
	if (_hasCmws) then {["AUTO:", "BYPASS:"] select (_vehicle getVariable ["hct_h60_weapons_cmws_isBypass", false])} else {"NOT INST"}
]
