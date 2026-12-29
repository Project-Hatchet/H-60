#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_setup
 *
 * Hatchet module hook: weapons-system defaults on the vehicle and its MFD slots.
 *
 * params [(object) vehicle]
 */

params ["_vehicle"];

_vehicle setVariable ["hct_h60_hellfire_laserCodeIndex", _vehicle getVariable ["hct_h60_hellfire_laserCodeIndex", 0], true];

_vehicle setVariable ["hct_h60_hellfire_lastLaunchTime", 0];
_vehicle setVariable ["hct_h60_hellfire_impactTime", -1];

{
  _vehicle setUserMFDValue [_x, 0];
} forEach [
	USERMFDV_HELLFIRE_BOX,
  USERMFDV_HELLFIRE_TRA,
  USERMFDV_PRI_CH,
  USERMFDV_ALT_CH,
  USERMFDV_ADVISORIES,
  USERMFDV_LST_MODE
];

// The spot tracker and the designator keep the codes the crew set: getting in used to put them
// back to the first one
_vehicle setUserMFDValue [USERMFDV_LST, _vehicle getVariable ["hct_h60_weapons_lstCode", 0]];
[_vehicle] call hct_h60_weapons_fnc_setDesignator;

true
