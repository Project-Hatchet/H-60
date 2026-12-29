#include "script_component.hpp"
/*
 * hct_h60_flir_fnc_interaction
 *
 * Handles the FLIR page's MFD buttons (waypoint slew/create, stabilisation, laser channels, ...).
 *
 * params [(object) vehicle, (string) button, (any) value]
 */

params ["_vehicle", "_button", "_var"];
	// systemchat str _this;
switch (_button) do {
	case "WAYPT_SLEW": {
		call hct_h60_flir_fnc_keyTdcSlewWaypoint;
	};
	case "WAYPT_CREATE": {
		call hct_h60_flir_fnc_keyTdcWaypointSet;
	};
	case "LST_CHAN": {
		private _code = _vehicle getVariable ["hct_h60_weapons_lstCode", 0];
		_vehicle setVariable ["hct_h60_weapons_lstCode", (_code + 1) % (count hct_h60_weapons_laserCodes), true];
	};
	case "LST_MODE": {
		//private _laserCodeIndex = _vehicle ammoOnPylon 47;
    private _laserCodeIndex = getUserMFDValue _vehicle select USERMFDV_LST_MODE;
		if (_laserCodeIndex == -1) then {_laserCodeIndex = 0};
		if (_laserCodeIndex < 2) then {_laserCodeIndex = _laserCodeIndex + 1} else {_laserCodeIndex = 0};
		//[_vehicle, 47, _laserCodeIndex] call hct_h60_mfd_fnc_setPylonValue;
    _vehicle setUserMFDValue [USERMFDV_LST_MODE, _laserCodeIndex];
		if (_laserCodeIndex == 2) then {
			_vehicle setVariable ["hct_h60_flir_lstTrackStartTime", time + 5, true];
		};
	};
	case "LRFD_CHAN": {
		// steps the code of whichever designator is in use
		private _codes = +(_vehicle getVariable ["hct_h60_weapons_dsgCodes", [0, 1]]);
		private _active = _vehicle getVariable ["hct_h60_weapons_dsgActive", 0];
		_codes set [_active, ((_codes # _active) + 1) % (count hct_h60_weapons_laserCodes)];
		[_vehicle, _codes] call hct_h60_weapons_fnc_setDesignator;
	};
	// The FMS's LASER CODES page. _var: 0 DSG1, 1 DSG2. The one not in use is put in use;
	// the one in use steps through codes A to D, the four the page lists.
	case "DSG": {
		if ((_vehicle getVariable ["hct_h60_weapons_dsgActive", 0]) != _var) exitWith {
			[_vehicle, [], _var] call hct_h60_weapons_fnc_setDesignator;
		};
		private _codes = +(_vehicle getVariable ["hct_h60_weapons_dsgCodes", [0, 1]]);
		private _code = _codes # _var;
		_codes set [_var, [0, _code + 1] select (_code < 3)];
		[_vehicle, _codes] call hct_h60_weapons_fnc_setDesignator;
	};
	case "LST_CODE": {
		private _code = _vehicle getVariable ["hct_h60_weapons_lstCode", 0];
		_vehicle setVariable ["hct_h60_weapons_lstCode", [0, _code + 1] select (_code < 3), true];
	};
	case "UNSTOW": {
		// systemchat str _this;
		_vehicle setVariable ["hct_h60_flir_boot_time", _vehicle getVariable ["hct_h60_flir_boot_time",cba_missionTime], true];
		// _vehicle setVariable ["hct_h60_flir_stowed", false, true];
		// [_vehicle, _var, 5] call hct_h60_mfd_fnc_switchPage;
	};
	case "STOW": {
		if (call hct_h60_flir_otherPilotHasControl) exitWith {};
		[_vehicle, false] call hct_h60_flir_fnc_setScan;
		if (isLaserOn _vehicle) then {[_vehicle] call hct_h60_flir_fnc_toggleLaser};
		[[], objNull, objNull, true] call hct_h60_flir_fnc_syncPilotCamera; // drop any lock, for both pilots
		// without its deploy time cleared, fnc_perSecond would deploy the FLIR again
		_vehicle setVariable ["hct_h60_flir_boot_time", nil, true];
		_vehicle setVariable ["hct_h60_flir_stowed", true, true];
		// MFDs showing the FLIR go back to its DEPLOY page
		{
			if (abs (((getUserMFDValue _vehicle) # _x) - 5) < 0.99) then {
				[_vehicle, _x, 5, true] call hct_h60_mfd_fnc_switchPage;
			};
		} forEach [USERMFDV_MFD1PAGE, USERMFDV_MFD2PAGE, USERMFDV_MFD3PAGE, USERMFDV_MFD4PAGE];
	};
	// The FMS's EOS POINT CONTROL page. _var: "FPLN" or "TGT"
	case "POINT": {
		[_vehicle, _var] call hct_h60_flir_fnc_slewToPoint;
		[_vehicle] call hct_h60_fms_fnc_perSecond;
	};
	// Lets go of the point, a lock or a scan and leaves the EOS looking where it was
	case "POINT_MAN": {
		if (!hct_h60_flir_controllable) exitWith {};
		if (_vehicle getVariable ["hct_h60_flir_stowed", true]) exitWith {};
		if (call hct_h60_flir_otherPilotHasControl) exitWith {};
		private _dir = _vehicle vectorWorldToModelVisual ([_vehicle] call hct_h60_flir_fnc_getLookDir);
		_vehicle setPilotCameraTarget objNull;
		_vehicle setPilotCameraDirection _dir;
		[[], objNull, objNull, true] call hct_h60_flir_fnc_syncPilotCamera;
		[_vehicle] call hct_h60_fms_fnc_perSecond;
	};
	// The FMS's LASER CONTROL page
	case "LASER_ARM": {
		_vehicle setVariable ["hct_h60_weapons_laser_isSafe", !(_vehicle getVariable ["hct_h60_weapons_laser_isSafe", true]), true];
	};
	case "LASER_ON": {
		_vehicle setVariable ["hct_h60_weapons_laser_isOn", !(_vehicle getVariable ["hct_h60_weapons_laser_isOn", true]), true];
	};
	// The FMS's EOS CONTROL and SCAN CONTROL pages
	case "EOS_POWER": {
		private _isOff = (_vehicle getVariable ["hct_h60_flir_stowed", true]) && {(_vehicle getVariable ["hct_h60_flir_boot_time", -1]) == -1};
		[_vehicle, ["STOW", "UNSTOW"] select _isOff] call hct_h60_flir_fnc_interaction;
	};
	case "SCAN_MODE": {
		if (!hct_h60_flir_controllable) exitWith {};
		if (call hct_h60_flir_otherPilotHasControl) exitWith {};
		if (_vehicle getVariable ["hct_h60_flir_stowed", true]) exitWith {};
		// still slewing out after a deploy
		if (cba_missionTime < (_vehicle getVariable ["hct_h60_flir_boot_time", -100]) + 25) exitWith {};
		[_vehicle, (_vehicle getVariable ["hct_h60_flir_scan", []]) isEqualTo []] call hct_h60_flir_fnc_setScan;
	};
	case "SCAN_WIDTH": {
		_vehicle setVariable ["hct_h60_flir_scanWidth", [15, 30] select ((_vehicle getVariable ["hct_h60_flir_scanWidth", 15]) == 15), true];
		if ((_vehicle getVariable ["hct_h60_flir_scan", []]) isNotEqualTo []) then {[_vehicle, true] call hct_h60_flir_fnc_setScan};
	};
	case "SCAN_RATE": {
		_vehicle setVariable ["hct_h60_flir_scanRateHigh", !(_vehicle getVariable ["hct_h60_flir_scanRateHigh", false]), true];
		if ((_vehicle getVariable ["hct_h60_flir_scan", []]) isNotEqualTo []) then {[_vehicle, true] call hct_h60_flir_fnc_setScan};
	};
};

// made safe or switched off while lasing
if (_button in ["LASER_ARM", "LASER_ON"] && {isLaserOn _vehicle} && {!([_vehicle, "Laserdesignator_pilotCamera"] call hct_h60_weapons_fnc_canFire)}) then {
	[_vehicle] call hct_h60_flir_fnc_toggleLaser;
};

[_vehicle] call hct_h60_flir_fnc_updateEosText;
