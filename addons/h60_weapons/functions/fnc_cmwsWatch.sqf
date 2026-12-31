#include "script_component.hpp"
#include "..\cm_component.hpp"
/*
 * hct_h60_weapons_fnc_cmwsWatch
 *
 * AUTO: releases flares at a heat seeking missile coming at the aircraft, and again after
 * a pause while one still is. Only airborne (WOW), armed, not in BYPASS, and with the CMWS
 * fitted and working. Runs only while there are missiles to watch. Never chaff.
 *
 * params [(array), (number) per-frame handler]
 */

params ["", "_handle"];

GVAR(missiles) = GVAR(missiles) select {!isNull _x};
if (GVAR(missiles) isEqualTo [] || {isNil "hct_vehicle"} || {isNull hct_vehicle}) exitWith {
	GVAR(missiles) = [];
	GVAR(cmwsPFH) = -1;
	[_handle] call CBA_fnc_removePerFrameHandler;
};

private _vehicle = hct_vehicle;
if (
	!local _vehicle
	|| {!alive _vehicle}
	|| {[_vehicle] call hct_h60_weapons_fnc_cmIsHeld}
	|| {_vehicle getVariable ["hct_h60_weapons_cmws_isBypass", false]}
	|| {(_vehicle getHitPointDamage "hitRWR") > 0.5} // CMWS FAIL
	|| {getNumber (configOf _vehicle >> "incomingMissileDetectionSystem") == 0}
	|| {CBA_missionTime < (_vehicle getVariable ["hct_h60_weapons_cmwsHold", -1])}
) exitWith {};

private _incoming = GVAR(missiles) findIf {
	private _relPos = (getPosASL _x) vectorDiff (getPosASL _vehicle);
	private _relVel = (velocity _x) vectorDiff (velocity _vehicle);
	private _closing = -(_relPos vectorDotProduct _relVel);
	private _speed2 = _relVel vectorDotProduct _relVel;
	vectorMagnitude _relPos < CMWS_RANGE
	&& {_closing > 0} // not once it is past
	&& {_speed2 > 1}
	&& {((getShotParents _x) param [0, objNull]) != _vehicle}
	&& {
		missileTarget _x == _vehicle || {
			private _ttg = _closing / _speed2;
			_ttg < CMWS_MAX_TTG && {vectorMagnitude (_relPos vectorAdd (_relVel vectorMultiply _ttg)) < CMWS_MISS_DIST}
		}
	}
};
if (_incoming == -1) exitWith {};

private _delay = CM_AUTO_REACT_MIN + random (CM_AUTO_REACT_MAX - CM_AUTO_REACT_MIN);
_vehicle setVariable ["hct_h60_weapons_cmwsHold", CBA_missionTime + _delay + CM_AUTO_VOLLEYS * CM_VOLLEY_GAP + CM_AUTO_HOLD];
[_vehicle, "FLARE", CM_AUTO_VOLLEYS, _delay] call hct_h60_weapons_fnc_cmDispense;
