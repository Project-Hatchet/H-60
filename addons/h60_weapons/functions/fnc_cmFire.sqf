#include "script_component.hpp"
#include "..\cm_component.hpp"
/*
 * hct_h60_weapons_fnc_cmFire
 *
 * Fires one countermeasure cartridge, where the aircraft is local. The dispensers belong to
 * the pilot's seat, so somebody has to be in it. fnc_cmFired holds it if the crew has gone
 * to SAFE meanwhile.
 *
 * params [(object) vehicle, (string) "FLARE" or "CHAFF"]
 */

params ["_vehicle", "_type"];

if (!alive _vehicle || {!local _vehicle}) exitWith {};
private _pilot = _vehicle turretUnit [-1];
if (isNull _pilot) exitWith {};

private _launchers = [FLARE_LAUNCHERS, [CHAFF_LAUNCHER]] select (_type == "CHAFF");
private _fitted = _vehicle weaponsTurret [-1];
private _index = _launchers findIf {private _launcher = _x; _fitted findIf {_x == _launcher} != -1};
if (_index == -1) exitWith {};

(weaponState [_vehicle, [-1], _launchers # _index]) params ["", "", "", ["_loaded", ""], ["_rounds", 0]];
if (_loaded == "" || {_rounds < 1}) exitWith {};

private _magazines = magazinesAllTurrets _vehicle;
private _slot = _magazines findIf {(_x # 0) == _loaded && {(_x # 1) isEqualTo [-1]} && {(_x # 2) == _rounds}};
if (_slot == -1) exitWith {};
(_magazines # _slot) params ["", "", "", "_id", "_owner"];
_vehicle action ["UseMagazine", _vehicle, _pilot, _owner, _id];
