#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_keyGunTrigger
 *
 * The cyclic's gun triggers: hold to fire the 30MM or the DAP's miniguns, whatever weapon is
 * selected. Fired where the aircraft is local (fnc_ehGunTrigger).
 *
 * params [(string) "GUN" | "MINI", (bool) key is down]
 */

params ["_key", "_isDown"];

IS_EITHER_PILOT; // Sets _unit and _vehicle

[QGVAR(gunTrigger), [_vehicle, _key, _isDown, _unit], _vehicle] call CBA_fnc_targetEvent;
