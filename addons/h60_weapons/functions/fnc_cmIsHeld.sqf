#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_cmIsHeld
 *
 * Whether the countermeasure dispensers are held: SAFE on the FMS CMWS CONTROL page, or
 * weight on wheels. Holds every release, by hand or AUTO. The weapons' WOW override does not
 * reach the dispensers.
 *
 * params [(object) vehicle]
 */

params ["_vehicle"];

if (_vehicle getVariable ["hct_h60_weapons_cmws_isSafe", true]) exitWith {true};

[_vehicle] call hct_h60_weapons_fnc_isOnGround
