#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_interaction
 *
 * Handles the weapons page's MFD buttons (weapon cycling, laser channels, trajectory, master arm, ...).
 *
 * params [(object) vehicle, (string) button, (any) value]
 */

params ["_vehicle", "_button", "_var"];

private _cycleWeapon = {
	params ["_vehicle", "_options"];
	private _turret = _vehicle unitTurret hct_player;
	private _currentIdx = _options find (_vehicle currentWeaponTurret _turret);
	if (_currentIdx == -1) exitWith {
		private _allWeapons = _vehicle weaponsTurret _turret;
		private _common = _allWeapons arrayIntersect _options;
		if (_common isNotEqualTo []) then {
			_vehicle selectWeaponTurret [_common # 0, _turret];
		};
	};
	private _newIdx = if (_currentIdx < (count _options) - 1) then {_currentIdx + 1} else {0};
	_vehicle selectWeaponTurret [_options # _newIdx, _turret];
};

private _cycleLaserCodes = {
	params ["_vehicle", "_code", "_alt"];
	//private _laserCodeIndex = _vehicle ammoOnPylon _code;
  private _laserCodeIndex = getUserMFDValue _vehicle select _code;
	if (_laserCodeIndex == -1) then {_laserCodeIndex = 0};
	private _oldIndex = _laserCodeIndex;
  if (_laserCodeIndex < 5) then {_laserCodeIndex = _laserCodeIndex + 1} else {_laserCodeIndex = 0};

	//if (_vehicle ammoOnPylon _alt == _laserCodeIndex) then {[_vehicle, _alt, _oldIndex] call hct_h60_mfd_fnc_setPylonValue;	};
  if (getUserMFDValue _vehicle select _alt == _laserCodeIndex) then {_vehicle setUserMFDValue [_alt, _oldIndex]};

	//[_vehicle, _code, _laserCodeIndex] call hct_h60_mfd_fnc_setPylonValue;
  _vehicle setUserMFDValue [_code, _laserCodeIndex];
};

private _stationAssign = {
	params ["_vehicle", "_pylon", "_targetOwner"];
	// A station's slots: the store (or rocket zone A), then rocket zones B and E
	private _slots = switch (_pylon) do {
		case "LIB": {[1, 3, 5]};
		case "RIB": {[2, 4, 6]};
		default {[]}; // no H-60 has outboard stations
	};
	private _turret = [[0], [-1]] select (_targetOwner == "pilot");
  if (_turret isEqualTo [-1]) then {_turret = []};
  private _pylonsInfo = getAllPylonsInfo _vehicle;
  {
    (_pylonsInfo param [_x - 1, []]) params ["", "", "", ["_magazine", ""], "_ammo"];
    if (_magazine != "") then {
      [_vehicle, _turret, _magazine, _ammo, _x] call hct_h60_weapons_fnc_assignPylon;
    };
  } forEach _slots;
};

switch (_button) do {
	case "LASER": {
		[] call hct_h60_weapons_fnc_keyLaserDesignator;
	};
	case "PRI_CHAN": {
		[_vehicle, USERMFDV_PRI_CH, USERMFDV_ALT_CH] call _cycleLaserCodes;
	};
	case "ALT_CHAN": {
		[_vehicle, USERMFDV_ALT_CH, USERMFDV_PRI_CH] call _cycleLaserCodes;
	};
	case "HF_TRAJ": {
		private _launchMode = _vehicle getVariable ["ace_missileguidance_attackProfile", "hellfire"];
		private _nextMode = switch (_launchMode) do {
			case "hellfire_lo": {"hellfire"};
			case "hellfire": {"hellfire_hi"};
			case "hellfire_hi": {"hellfire_lo"};
			default {"hellfire"}; // another mod's profile: back into the cycle
		};
		_vehicle setVariable ["ace_missileguidance_attackProfile", _nextMode, true];
	};
	case "SEL_GUN": {
		[_vehicle, ["hct_chaingun_hedp", "hct_MH60M_M134_minigun"]] call _cycleWeapon;
	};
	case "SEL_RKT": {
		[_vehicle, ["hct_dagr", "hct_apkws", "missiles_DAR"]] call _cycleWeapon;
	};
	case "SEL_MSL": {
		[_vehicle, ["hct_hellfire_launcher", "hct_hellfire_launcher_N"]] call _cycleWeapon;
	};
	case "WOW_OVRD": {
		_vehicle setVariable ["hct_h60_weapons_wowOverride", !(_vehicle getVariable ["hct_h60_weapons_wowOverride", false]), true];
		[_vehicle] call hct_h60_weapons_fnc_updateArmStatus;
	};
	case "RKT_MODE": {
		[QGVAR(rocketMode), [_vehicle, _var], _vehicle] call CBA_fnc_targetEvent;
		// Shown at once; the aircraft's owner confirms it
		_vehicle setUserMFDValue [USERMFDV_WPN_RKTMODE, parseNumber (_var == "Burst")];
	};
	case "CMWS_ARM": {
		_vehicle setVariable ["hct_h60_weapons_cmws_isSafe", !(_vehicle getVariable ["hct_h60_weapons_cmws_isSafe", true]), true];
		[_vehicle] call hct_h60_fms_fnc_perSecond;
	};
	case "CMWS_MODE": {
		if (getNumber (configOf _vehicle >> "incomingMissileDetectionSystem") == 0) exitWith {}; // NOT INST
		_vehicle setVariable ["hct_h60_weapons_cmws_isBypass", !(_vehicle getVariable ["hct_h60_weapons_cmws_isBypass", false]), true];
		[_vehicle] call hct_h60_fms_fnc_perSecond;
	};
	case "RIB": {_this call _stationAssign};
	case "ROB": {_this call _stationAssign};
	case "LIB": {_this call _stationAssign};
	case "LOB": {_this call _stationAssign};
};

[_vehicle] call hct_h60_weapons_fnc_updateMFDValues;
