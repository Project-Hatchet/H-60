#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_isOnGround
 *
 * Weight on wheels, for holding weapons and countermeasures.
 *
 * params [(object) vehicle]
 */

params ["_vehicle"];

// HeliSim's squat switch is only read on the aircraft's owner, whose word decides
if (local _vehicle) then {
	((getUserMFDValue _vehicle) # USERMFDV_ONGROUND) > 0.5
} else {
	isTouchingGround _vehicle
}
