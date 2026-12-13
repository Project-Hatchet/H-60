#include "..\script_component.hpp"
/*
 * hct_h60_mfd_fnc_interaction_slew
 */
params ["_action", "_value"];
private _vehicle = vehicle player;
if (!([_vehicle, "mfd", QBASE_CLASS] call hct_core_fnc_hasModule)) exitWith {};

private _mfdState = (getUserMFDValue _vehicle) # USERMFDV_MFDSOI;
if (_action == "slewX" || _action == "slewY") exitWith {
	if (_mfdState == -1) then {
		if (_action == "slewX") then {hct_h60_mfd_slewX = _value;};
		if (_action == "slewY") then {hct_h60_mfd_slewY = _value;};
	} else {
		if (_action == "slewY") then {
			_vehicle setUserMFDValue [USERMFDV_MFDSOI, (_mfdState - _value) max 0 min 5];
		} else {
			_vehicle setUserMFDValue [USERMFDV_MFDSOI, 5];
		};
	};
};

if (_action == "slewAction" && _mfdState == -1) exitWith {
	_vehicle setUserMFDValue [USERMFDV_MFDSOI, 0];
};

if (_action == "slewAction") exitWith {
	switch (_mfdState) do {
		case 0: {
			[_vehicle,'waypt'] call hct_h60_mfd_fnc_interaction_tac;
		};
		case 1: {
			[_vehicle,'flir'] call hct_h60_mfd_fnc_interaction_tac;
		};
		case 2: {
			[_vehicle,'zoom', 1] call hct_h60_mfd_fnc_interaction_tac;
		};
		case 3: {
			[_vehicle,'zoom', -1] call hct_h60_mfd_fnc_interaction_tac;
		};
		case 5: {
			_vehicle setUserMFDValue [USERMFDV_MFDSOI, -1];
		};
	};
};
