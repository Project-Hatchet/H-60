#include "script_component.hpp"
/*
 * hct_h60_anvishud_fnc_configureHMD
 *
 * Applies user settings to ANVIS/HUD-24T from CBA options
 *
 * params (array)[(object) vehicle]
 */

params [["_vehicle", nil]];

if(isNil "_vehicle") exitWith {};

// A display that is on changes to the units set; one that is off stays off
if ((getUserMFDValue _vehicle # USERMFDV_ANVISHUDMODE) > 0) then {
  _vehicle setUserMFDValue [USERMFDV_ANVISHUDMODE, hct_h60_anvishud_settingUnits];
};

hct_h60_anvishud_settingColor params ["_r", "_g", "_b"];
hct_h60_anvishud_settingBrightness params ["_brightness"];
_vehicle setUserMFDValue [
  USERMFDV_HMD_R, _r, _g, _b, _brightness
  //USERMFDV_HMD_G, _g,
  //USERMFDV_HMD_B, _b,
  //USERMFDV_HMD_A, _brightness
];
