#include "script_component.hpp"
#include "..\cm_component.hpp"
/*
 * hct_h60_weapons_fnc_cmwsMissile
 *
 * Every projectile created on this machine. A heat seeking missile is watched, on the machine
 * that owns the H-60 its player is in, until it is gone (fnc_cmwsWatch).
 *
 * params: the "ProjectileCreated" event's
 */

if (isNil "hct_vehicle" || {!local hct_vehicle} || {!(hct_vehicle isKindOf "hct_H60_base")}) exitWith {};

params ["_missile"];

private _type = typeOf _missile;
private _isHeatSeeker = GVAR(heatSeekers) get _type;
if (isNil "_isHeatSeeker") then {
	_isHeatSeeker = false;
	if (_missile isKindOf "MissileBase") then {
		private _cfg = configFile >> "CfgAmmo" >> _type;
		private _lock = _cfg >> "weaponLockSystem"; // number, or a sum as text
		_lock = if (isNumber _lock) then {getNumber _lock} else {(getText _lock) call BIS_fnc_parseNumber};
		_isHeatSeeker = [_lock, 2] call BIS_fnc_bitwiseAND != 0
			|| {getText (_cfg >> "ace_missileguidance" >> "defaultSeekerType") == "IR"};
	};
	GVAR(heatSeekers) set [_type, _isHeatSeeker];
};
if (!_isHeatSeeker) exitWith {};

GVAR(missiles) pushBack _missile;
if (GVAR(cmwsPFH) == -1) then {
	GVAR(cmwsPFH) = [hct_h60_weapons_fnc_cmwsWatch, 0.2] call CBA_fnc_addPerFrameHandler;
};
