#include "script_component.hpp"
/*
 * hct_h60_weapons_fnc_setRocketMode
 *
 * Sets the unguided rockets' fire mode where the aircraft is local. It is kept for the next time
 * rockets are selected (fnc_ehWas), and applied now if they are. APKWS only fires singly.
 *
 * params [(object) vehicle, (string) "Single" | "Burst" (Ripple)]
 */

params ["_vehicle", "_mode"];

_vehicle setVariable ["hct_h60_weapons_rocketMode", _mode, true];

private _weapon = _vehicle currentWeaponTurret [-1];
if (_weapon isKindOf ["hct_hydra", configFile >> "CfgWeapons"]) then {
	_vehicle selectWeaponTurret [_weapon, [-1], _weapon, _mode];
};
