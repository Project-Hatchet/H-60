#include "script_component.hpp"
#include "..\cm_component.hpp"
/*
 * hct_h60_weapons_fnc_cmDispense
 *
 * Releases countermeasures in volleys, where the aircraft is local: one flare from every
 * bucket, or one chaff. One release of each kind at a time: a request during one is dropped.
 *
 * params [(object) vehicle, (string) "FLARE" or "CHAFF", (number) volleys (optional),
 *   (number) s before the first (optional),
 *   (bool) the first cartridge has already left, by a key press (optional)]
 */

params ["_vehicle", "_type", ["_volleys", 1], ["_delay", 0], ["_firstIsAway", false]];

if (!local _vehicle) exitWith {
	[QGVAR(cmDispense), _this, _vehicle] call CBA_fnc_targetEvent;
};

private _busyVar = "hct_h60_weapons_cmUntil_" + _type;
if (CBA_missionTime < (_vehicle getVariable [_busyVar, -1])) exitWith {};

private _perVolley = if (_type == "CHAFF") then {1} else {[2, 4] select HAS_FRONT_BUCKETS(_vehicle)};
private _last = _delay;
for "_volley" from 0 to (_volleys - 1) do {
	for "_bucket" from 0 to (_perVolley - 1) do {
		if (_firstIsAway && {_volley == 0} && {_bucket == 0}) then {continue};
		_last = _delay + _volley * CM_VOLLEY_GAP + _bucket * CM_BUCKET_GAP;
		[hct_h60_weapons_fnc_cmFire, [_vehicle, _type], _last] call CBA_fnc_waitAndExecute;
	};
};
// fnc_cmFired takes shots until then as part of this release, not as somebody's key press
_vehicle setVariable [_busyVar, CBA_missionTime + _last + 0.2];
