#include "script_component.hpp"
/*
 * hct_h60_flir_fnc_updateEosText
 *
 * Writes the FMS's EOS CONTROL, SCAN CONTROL, LASER CONTROL and LASER CODES pages, the
 * pointing sources of its EOS POINT CONTROL page, and the
 * EOS line of its Mission Systems menu.
 *
 * params [(object) vehicle]
 */

#define DEPLOY_TIME 25 // s from the deploy command until the turret has slewed out (fnc_perFrame)

params ["_vehicle"];

private _bootTime = _vehicle getVariable ["hct_h60_flir_boot_time", -1];
private _state = switch (true) do {
  case (_bootTime > -1 && {cba_missionTime < _bootTime + DEPLOY_TIME}): {":WARMUP"};
  case (_vehicle getVariable ["hct_h60_flir_stowed", true]): {":STANDBY"};
  default {":ON"};
};

private _laserSafe = _vehicle getVariable ["hct_h60_weapons_laser_isSafe", true];
private _dsgCodes = _vehicle getVariable ["hct_h60_weapons_dsgCodes", [0, 1]];
private _dsgActive = _vehicle getVariable ["hct_h60_weapons_dsgActive", 0];
// the other pilot may have changed it, and MFD values are not shared
if (((getUserMFDValue _vehicle) # USERMFDV_LRFD) != (_dsgCodes # _dsgActive)) then {
  _vehicle setUserMFDValue [USERMFDV_LRFD, _dsgCodes # _dsgActive];
};
// The spot tracker's code: the search runs on the aircraft's owner, so it needs it too
private _lstCode = _vehicle getVariable ["hct_h60_weapons_lstCode", 0];
if (((getUserMFDValue _vehicle) # USERMFDV_LST) != _lstCode) then {
  _vehicle setUserMFDValue [USERMFDV_LST, _lstCode];
};
private _dsg1 = format ["DSG1= %1", hct_h60_weapons_laserCodeLetters # (_dsgCodes # 0)];
private _dsg2 = format ["DSG2= %1", hct_h60_weapons_laserCodeLetters # (_dsgCodes # 1)];

// EOS POINT CONTROL: which source points the EOS, 0 none (stowed) / 1 MAN / 2 FPLN / 3 ACTIVE TGT
private _isDeployed = !(_vehicle getVariable ["hct_h60_flir_stowed", true]);
private _pointMode = [0, 1 + ((_vehicle getVariable ["hct_h60_flir_pointMode", [0]]) # 0)] select _isDeployed;
if (((getUserMFDValue _vehicle) # USERMFDV_EOSPOINT) != _pointMode) then {
  _vehicle setUserMFDValue [USERMFDV_EOSPOINT, _pointMode];
};
// "*" in use; an arrow only when there is a point to go to
private _hasFpln = _isDeployed && {(["FPLN"] call hct_h60_fms_fnc_getNavPoint) isNotEqualTo []};
private _hasTgt = _isDeployed && {(["TGT"] call hct_h60_fms_fnc_getNavPoint) isNotEqualTo []};

// set in fnc_perFrame; another aircraft's range does not count
(missionNamespace getVariable ["hct_h60_flir_lastRange", [objNull, 0]]) params ["_rangeVehicle", "_range"];

{
  _vehicle setUserMFDText _x;
} forEach [
  // no arrow without an EOS: there is no page to open
  [USERMFDT_EOSMENU, ["EOS", "EOS >"] select (_vehicle call hct_h60_flir_fnc_isInstalled)],
  [USERMFDT_EOSSTATE, _state],
  [USERMFDT_EOSRATE, ["LOW:", "HIGH:"] select (_vehicle getVariable ["hct_h60_flir_scanRateHigh", false])],
  [USERMFDT_EOSWIDTH, format ["%1:", _vehicle getVariable ["hct_h60_flir_scanWidth", 15]]],
  [USERMFDT_EOSSCAN, ["ON:", "OFF:"] select ((_vehicle getVariable ["hct_h60_flir_scan", []]) isEqualTo [])],
  [USERMFDT_LSRSAFE, ["", ":SAFE"] select _laserSafe],
  [USERMFDT_LSRARM, [":ARM", ""] select _laserSafe],
  [USERMFDT_LSRON, [":OFF", ":ON"] select (_vehicle getVariable ["hct_h60_weapons_laser_isOn", true])],
  [USERMFDT_LSRRANGE, if (_rangeVehicle == _vehicle) then {format ["%1KM", (_range / 1000) toFixed 2]} else {"--.--KM"}],
  [USERMFDT_DSG1ON, ["", "*" + _dsg1] select (_dsgActive == 0)],
  [USERMFDT_DSG1OFF, [":" + _dsg1, ""] select (_dsgActive == 0)],
  [USERMFDT_DSG2ON, ["", "*" + _dsg2] select (_dsgActive == 1)],
  [USERMFDT_DSG2OFF, [":" + _dsg2, ""] select (_dsgActive == 1)],
  [USERMFDT_PTFPLN, if (_pointMode == 2) then {"*FPLN"} else {["FPLN", "< FPLN"] select _hasFpln}],
  [USERMFDT_PTMAN, if (_pointMode == 1) then {"*MAN"} else {["MAN", "< MAN"] select _isDeployed}],
  [USERMFDT_PTTGT, if (_pointMode == 3) then {"ACTIVE TGT*"} else {["ACTIVE TGT", "ACTIVE TGT >"] select _hasTgt}],
  [USERMFDT_LSTCODE, format ["LST= %1:", hct_h60_weapons_laserCodeLetters # _lstCode]]
];
