#include "script_component.hpp"
#include "..\cm_component.hpp"
/*
 * hct_h60_weapons_fnc_getCmCount
 *
 * Cartridges left of one countermeasure, or -1 with no dispenser for it fitted.
 *
 * params [(object) vehicle, (string) "FLARE" or "CHAFF"]
 */

params ["_vehicle", "_type"];

private _isChaff = _type == "CHAFF";
private _launchers = [FLARE_LAUNCHERS, [CHAFF_LAUNCHER]] select _isChaff;
if ((_vehicle weaponsTurret [-1]) findIf {private _weapon = _x; _launchers findIf {_x == _weapon} != -1} == -1) exitWith {-1};

private _count = 0;
{
	_x params ["_magazine", "_turret", "_rounds"];
	if (_turret isNotEqualTo [-1]) then {continue};
	private _ammo = getText (configFile >> "CfgMagazines" >> _magazine >> "ammo");
	if (_ammo isKindOf ["CMflareAmmo", configFile >> "CfgAmmo"] && {_isChaff isEqualTo (_ammo == "hct_ammo_chaff")}) then {
		_count = _count + _rounds;
	};
} forEach magazinesAllTurrets _vehicle;

_count
