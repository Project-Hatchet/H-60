#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_keyChaff
 *
 * The Dispense Chaff key: either pilot. Chaff is only ever released by hand.
 */

IS_EITHER_PILOT;
if ([hct_vehicle] call hct_h60_weapons_fnc_cmIsHeld) exitWith {};

[hct_vehicle, "CHAFF"] call hct_h60_weapons_fnc_cmDispense;
