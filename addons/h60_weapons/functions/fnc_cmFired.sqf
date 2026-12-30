#include "script_component.hpp"
#include "..\cm_component.hpp"
/*
 * hct_h60_weapons_fnc_cmFired
 *
 * Every countermeasure cartridge an H-60 fires comes through here, on every machine, whoever
 * fired it: the pilot's countermeasure key (Arma's own), another seat's (the interaction
 * framework's), the chaff key or AUTO.
 *  - SAFE, or on the ground: the cartridge is taken back.
 *  - Chaff leaves only by the chaff key. The framework picks a dispenser at random for the
 *    crew chiefs, and the pilot's key may have chaff selected: they get flares instead.
 *  - A key press fires one flare, and one from each of the other buckets follows it.
 *  - Flares leave downward and chaff upward, from their own buckets.
 * An aircraft flown by the AI keeps Arma's behavior, armed all the time.
 *
 * State, on the vehicle and shared with everyone:
 *   hct_h60_weapons_cmws_isSafe (bool, unset = safe)
 *   hct_h60_weapons_cmws_isBypass (bool, unset = AUTO)
 *
 * params: the "Fired" event's
 */

params ["_vehicle", "_weapon", "", "", "", "_magazine", "_projectile"];

private _isChaff = _weapon == CHAFF_LAUNCHER;
if (!_isChaff && {FLARE_LAUNCHERS findIf {_x == _weapon} == -1}) exitWith {};

private _isCrewed = [driver _vehicle, _vehicle turretUnit [0]] findIf {isPlayer _x} != -1;
private _isSafe = _isCrewed && {[_vehicle] call hct_h60_weapons_fnc_cmIsHeld};
private _isKeyPress = _isCrewed && {local _vehicle}
	&& {CBA_missionTime > (_vehicle getVariable ["hct_h60_weapons_cmUntil_" + (["FLARE", "CHAFF"] select _isChaff), -1])};

if (_isSafe || {_isKeyPress && _isChaff}) exitWith {
	deleteVehicle _projectile;
	if (!local _vehicle) exitWith {};
	// next frame: the round is off the count by then
	[{
		params ["_vehicle", "_magazine"];
		private _full = getNumber (configFile >> "CfgMagazines" >> _magazine >> "count");
		_vehicle setMagazineTurretAmmo [_magazine, ((_vehicle magazineTurretAmmo [_magazine, [-1]]) + 1) min _full, [-1]];
	}, [_vehicle, _magazine]] call CBA_fnc_execNextFrame;
	if (!_isSafe) then {
		[_vehicle, "FLARE"] call hct_h60_weapons_fnc_cmDispense;
	};
};

if (_isKeyPress) then {
	[_vehicle, "FLARE", 1, 0, true] call hct_h60_weapons_fnc_cmDispense;
};

if (isNull _projectile) exitWith {};

// Each bucket in turn: [memory point, m ahead of it, direction out / forward / up].
// Out is away from the aircraft on the point's own side. The chaff bucket has no point of its
// own: it is just ahead of the rear flares. launcher2 is on the left.
private _buckets = if (_isChaff) then {
	private _left = ["flare_launcher2", 0.44, [1, -0.3, 0.45]];
	// the 30 round magazine is the aircraft with the left bucket only
	if (_magazine == "hct_30Rnd_chaff") exitWith {[_left]};
	[_left, ["flare_launcher1", 0.44, [1, -0.3, 0.45]]]
} else {
	private _rear = [["flare_launcher2", 0, [1, -0.5, -0.7]], ["flare_launcher1", 0, [1, -0.5, -0.7]]];
	if HAS_FRONT_BUCKETS(_vehicle) then {
		_rear append [["flare_launcher_3", 0, [1, 0.3, -0.7]], ["flare_launcher_4", 0, [1, 0.3, -0.7]]];
	};
	_rear
};
private _turnVar = "hct_h60_weapons_cmTurn_" + (["FLARE", "CHAFF"] select _isChaff);
private _turn = _vehicle getVariable [_turnVar, 0];
_vehicle setVariable [_turnVar, _turn + 1];
(_buckets # (_turn % count _buckets)) params ["_point", "_ahead", "_direction"];

private _position = _vehicle selectionPosition [_point, "Memory"];
if (_position isNotEqualTo [0, 0, 0]) then {
	private _outward = [1, -1] select (_position # 0 < 0);
	_position = _position vectorAdd [0, _ahead, 0];
	_direction = vectorNormalized (
		[_outward * (_direction # 0), _direction # 1, _direction # 2]
		vectorAdd [random [-0.15, 0, 0.15], random [-0.15, 0, 0.15], random [-0.1, 0, 0.1]]
	);
	private _speed = getNumber (configFile >> "CfgMagazines" >> _magazine >> "initSpeed");
	_projectile setPosASL (_vehicle modelToWorldVisualWorld _position);
	_projectile setVelocity ((velocity _vehicle) vectorAdd ((_vehicle vectorModelToWorldVisual _direction) vectorMultiply _speed));
};

if (hasInterface && {_weapon != "CMFlareLauncher"}) then { // Arma's own launcher has its sound
	// The AH-64D's sound (fza_ah64_ase), for flares and chaff alike as on theirs. Used with the AH-64D team's permission
	playSound3D ["z\vtx\addons\uh60_weapons\audio\countermeasures\flare_launch.ogg", _vehicle, false, _vehicle modelToWorldVisualWorld _position, 1, 1, 300, 0, true];
};
