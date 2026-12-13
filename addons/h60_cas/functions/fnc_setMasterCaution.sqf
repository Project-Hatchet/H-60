#include "script_component.hpp"
/*
 * hct_h60_cas_fnc_setMasterCaution
 *
 * Lights the MASTER CAUTION capsules, or puts them out and acknowledges the cautions.
 *
 * Arguments:
 * 0: The helicopter <OBJECT>
 * 1: true lights the capsules; false acknowledges every caution that has been up for two
 *    seconds, and puts the capsules out if that was all of them <BOOL>
 * 2: With 1 false: forget every caution instead, so those still active come back as new <BOOL>
 */

#define ACK_AFTER_SEC 2

params ["_vehicle", ["_on", true], ["_reset", false]];

// if we're enabling it then do this
if (_on) exitWith {
	_vehicle animate ["CautionMasterCaution",1];
};

// otherwise we're clearing it

// Each caution is [state, sequence, text, box, time] - fnc_updateCautions. State 2 is
// unacknowledged, 1 acknowledged, 0 not active
private _cautions = values (_vehicle getVariable ["hct_h60_cas_cautions", createHashMap]);
private _tooNew = 0;
if (_reset) then {
	hct_h60_cas_cautionsLog = [];
	{ _x set [0, 0] } forEach _cautions;
} else {
	// A caution is acknowledged only once it has been up for two seconds (TM 2-79 c). A
	// newer one stays as it is, with the capsules lit, until the next press
	{
		if ((_x # 0) == 2) then {
			if ((CBA_missionTime - (_x # 4)) >= ACK_AFTER_SEC) then { _x set [0, 1] } else { _tooNew = _tooNew + 1 };
		};
	} forEach _cautions;
};

_vehicle animate ["CautionMasterCaution", parseNumber (_tooNew > 0)];
hct_h60_cas_cautionsUnacked = _tooNew;
[_vehicle,false] call hct_h60_cas_fnc_updateOverlayList;
[_vehicle] call hct_h60_cas_fnc_drawBoxes;
