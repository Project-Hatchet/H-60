#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_keyWas
 *
 * The weapon action switch (WAS) keys, on aircraft that have the switch's empty position
 * (hct_wpn_was: the DAP and the MH-60S with pylons). Both cyclics work the one selection, kept
 * where the aircraft is local (fnc_ehWas).
 *
 * params [(string) "LEFT" | "RIGHT" | "FORE" | "AFT"]
 */

params ["_input"];

IS_EITHER_PILOT; // Sets _unit and _vehicle
if !("hct_wpn_was" in (_vehicle weaponsTurret [-1])) exitWith {};

[QGVAR(was), [_vehicle, _input], _vehicle] call CBA_fnc_targetEvent;
