#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_cmIsHeld
 *
 * Whether the countermeasure dispensers are held: SAFE on the FMS CMWS CONTROL page, or
 * weight on wheels. Holds every release, by hand or AUTO.
 *
 * params [(object) vehicle]
 */

params ["_vehicle"];

if (_vehicle getVariable ["hct_h60_weapons_cmws_isSafe", true]) exitWith {true};

// HeliSim's squat switch is only read on the aircraft's owner, whose word decides
if (local _vehicle) then {
	((getUserMFDValue _vehicle) # USERMFDV_ONGROUND) > 0.5
} else {
	isTouchingGround _vehicle
}
