#include "script_component.hpp"
/*
 * hct_h60_flir_fnc_perFrame
 *
 * Hatchet module hook: FLIR per-frame - damage grain, stowed blackout, key input and slew, laser tracking, boot slew.
 *
 * params [(object) vehicle, (number) frame time]
 *
 * Inputs read: pilotCamera, zoomIn/zoomOut, cameraVisionMode, AimDown/Left/Right/Up
 */

params ["_vehicle", "_frameTime"];

private _inFullScreenCam = (hct_h60_flir_isInScriptedCamera || cameraView == "GUNNER");

if (player in [driver _vehicle, _vehicle turretUnit [0]]) then {
  private _hadControl = player getVariable ["hct_h60_flir_hasControl", false];
  private _hasControl = _inFullScreenCam && {
    !(false call hct_h60_flir_otherPilotHasControl) || {_hadControl && {player == driver _vehicle}}
  };
  if (_hasControl isNotEqualTo _hadControl) then {
    player setVariable ["hct_h60_flir_hasControl", _hasControl, true];
  };
};

// post-process effects are switched only when their state changes
private _grainOn = _inFullScreenCam && {(_vehicle getHitPointDamage "FlirHit") > 0.5};
if (isNil "hct_h60_flir_grainOn" || {hct_h60_flir_grainOn isNotEqualTo _grainOn}) then {
  hct_h60_flir_grainOn = _grainOn;
  hct_h60_flir_grainEffect ppEffectEnable _grainOn;
  hct_h60_flir_grainEffect ppEffectCommit 0;
};

if (!hct_h60_flir_isPipHidden || {_inFullScreenCam}) then {
  [_vehicle] call hct_h60_flir_fnc_handleKeyInputs;
  [_vehicle] call hct_h60_flir_fnc_handleSlew;
};

if (getUserMFDValue _vehicle select USERMFDV_LST_MODE > 0) then {
  _this call hct_h60_flir_fnc_laserTrack;
};

// LAST RANGE on the FMS's LASER CONTROL page: every machine reads the same laser spot itself
private _isLasing = isLaserOn _vehicle;
if (_isLasing) then {
  private _spot = laserTarget _vehicle;
  if (!isNull _spot) then {hct_h60_flir_lastRange = [_vehicle, _vehicle distance _spot]};
};
// and its LRF/D line follows the laser at once, however it was fired
if ((missionNamespace getVariable ["hct_h60_flir_wasLasing", false]) isNotEqualTo _isLasing) then {
  hct_h60_flir_wasLasing = _isLasing;
  [_vehicle] call hct_h60_flir_fnc_updateEosText;
};

private _scan = _vehicle getVariable ["hct_h60_flir_scan", []];
if (_scan isNotEqualTo []) then {
  [_vehicle, _scan] call hct_h60_flir_fnc_scan;
};

private _flirStowed = _vehicle getVariable ["hct_h60_flir_stowed", true];
private _blackOn = _flirStowed && _inFullScreenCam;
if (isNil "hct_h60_flir_blackOn" || {hct_h60_flir_blackOn isNotEqualTo _blackOn}) then {
  hct_h60_flir_blackOn = _blackOn;
  hct_h60_flir_blackColor ppEffectEnable _blackOn;
  hct_h60_flir_blackColor ppEffectCommit 0;
};
// tell the player once per entry into stowed fullscreen (was a hint every frame)
if (_blackOn) then {
  if !(missionNamespace getVariable ["hct_h60_flir_stowedHintShown", false]) then {
    hct_h60_flir_stowedHintShown = true;
    hint (localize "STR_hct_h60_flir_PayloadStowed");
  };
} else {
  hct_h60_flir_stowedHintShown = false;
};

if (_vehicle getVariable ["hct_h60_flir_stowed", true]) then {
    _vehicle setPilotCameraTarget objNull;
    _vehicle setPilotCameraRotation [
      rad (180),
      rad (80)
    ];
};

private _bootTime = _vehicle getVariable ["hct_h60_flir_boot_time", -1];
if (_bootTime > -1) then {
  private _timeRemaining = (_bootTime + 25) - cba_missionTime;
  if (_timeRemaining > 0) then {
    private _slewProgress = _timeRemaining / 5;
    // systemChat str ["DEPLOYING", _timeRemaining, _slewProgress];
    _vehicle setPilotCameraTarget objNull;
    _vehicle setPilotCameraRotation [
      rad (_slewProgress * 180),
      rad (0)
    ];
  };
};

// Skip the camera/overlay updates only when NO FLIR view is on screen.
if (hct_h60_flir_isPipHidden && {!_inFullScreenCam}) exitWith {};

[_vehicle] call hct_h60_flir_fnc_updateCamera;
_this call hct_h60_flir_fnc_updateUIValues;

