#include "script_component.hpp"
/*
 * Author: Ampersand
 * Handle the Fire Selected Weapon key.
 *
 * Arguments:
 * 0: Is Key Down <BOOLEAN>
 *
 * Return Value:
 * None
 *
 * Example:
 * [true] call hct_h60_weapons_fnc_keyFireSelected
 */

IS_EITHER_PILOT; // Sets _unit and _vehicle
// The release always goes through: a key let go after the weapon was made safe has to stop the gun.
// Whether the weapon may fire is checked where it fires (fnc_ehFireSelected).

["hct_fireSelected", _this + [_vehicle, _unit], driver _vehicle] call CBA_fnc_targetEvent;
