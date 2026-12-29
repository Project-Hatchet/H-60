#include "\z\vtx\addons\uh60_flir\script_component.hpp"
/*
 * hct_h60_flir_fnc_perSecond
 *
 * handles occasional updates of data for FLIR
 *
 * params (array)[(object) vehicle]
 */

params ["_vehicle"];

// (Use Scripted Camera setting removed - the FLIR ball always animates from
// the camera while the copilot turret optics are disabled, #560)
if (hct_h60_flir_setting_animateTurret && {local _vehicle}) then {
  [_vehicle] call hct_h60_flir_fnc_syncAnimation;
};

// The HMD draws the FLIR's line of sight once the FLIR is deployed
private _flirCue = parseNumber !(_vehicle getVariable ["hct_h60_flir_stowed", true]);
if (((getUserMFDValue _vehicle) # USERMFDV_HMD_FLIRCUE) != _flirCue) then {
  _vehicle setUserMFDValue [USERMFDV_HMD_FLIRCUE, _flirCue];
};

// Holding on this player's waypoint or map mark: follow it when it changes, and go back to MAN,
// still looking at the same spot, when it is gone (fnc_slewToPoint)
(_vehicle getVariable ["hct_h60_flir_pointMode", [0]]) params ["_pointMode", ["_pointPlayer", objNull], ["_pointPos", []]];
if (_pointMode != 0 && {_pointPlayer == player}) then {
  private _source = ["FPLN", "TGT"] select (_pointMode == 2);
  private _newPos = [_source] call hct_h60_fms_fnc_getNavPoint;
  if (_newPos isEqualTo _pointPos) exitWith {};
  if (_newPos isEqualTo []) exitWith {
    _vehicle setVariable ["hct_h60_flir_pointMode", [0], true];
  };
  if !(false call hct_h60_flir_otherPilotHasControl) then {
    [_vehicle, _source] call hct_h60_flir_fnc_slewToPoint;
  };
};

[_vehicle] call hct_h60_flir_fnc_updateEosText;

if (_vehicle getVariable ["hct_h60_flir_stowed", true]) then {
  private _bootTime = _vehicle getVariable ["hct_h60_flir_boot_time", -1];
  if (_bootTime == -1) then {
    _vehicle setUserMFDText [USERMFDT_FLIRTAPE, "PRESS DEPLOY TO PREPARE FLIR PAYLOAD"];
  } else {
    if (cba_missionTime < _bootTime + 20) then {
      // must be cba_missionTime (and not 'time') to match
      // _vehicle setVariable ["hct_h60_flir_boot_time", _vehicle getvariable ["hct_h60_flir_boot_time",cba_missionTime], true];
      // in \addons\uh60_flir\functions\fnc_interaction.sqf
      private _timeRemaining = (_bootTime + 20) - cba_missionTime;
      _vehicle setUserMFDText [USERMFDT_FLIRTAPE, format["PREPARING PAYLOAD %1", floor _timeRemaining]];
    } else {
      if (player == driver _vehicle || {isNull (driver _vehicle)}) then {
        _vehicle setVariable ["hct_h60_flir_stowed", false, true];
      };
      {
        if ((getUserMFDValue _vehicle) # _x > 5 - 0.99 && (getUserMFDValue _vehicle) # _x < 5 + 0.99) then { // every MFD on the FLIR page, not only the first
          [_vehicle, _x, 5, true] call hct_h60_mfd_fnc_switchPage;
        };
      } forEach [USERMFDV_MFD1PAGE, USERMFDV_MFD2PAGE, USERMFDV_MFD3PAGE, USERMFDV_MFD4PAGE];
    };
  };
};
