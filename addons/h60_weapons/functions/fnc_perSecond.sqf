/*
 * hct_h60_weapons_fnc_perSecond
 *
 * Hatchet module hook: weapons page values, arming status, and the block on either pilot's
 * trigger while the selected weapon is safe.
 *
 * params [(object) vehicle]
 */

params ["_vehicle"];

[_vehicle] call hct_h60_weapons_fnc_updateMFDValues;
[_vehicle] call hct_h60_weapons_fnc_updateArmStatus;

if (ace_player != driver _vehicle && {(_vehicle unitTurret ace_player) isNotEqualTo [0]}) exitWith {};
if (!isNil {ace_player getVariable "hct_masterArm_actionID"}) exitWith {};

// Stays on while the unit is in a pilot seat, and takes itself off afterwards. Its condition
// is read all the time, so a weapon made safe or armed takes effect at once.
ace_player setVariable ["hct_masterArm_actionID", [
  ace_player, "DefaultAction", {
    params ["", "_unit"];
    private _vehicle = vehicle _unit;
    private _turret = _vehicle unitTurret _unit;
    if (
      _vehicle == _unit || // Is Not in vehicle
      {!(_vehicle isKindOf "hct_H60_base")} ||
      {_unit != driver _vehicle && {_turret isNotEqualTo [0]}}
    ) exitWith {
      private _ehID = _unit getVariable "hct_masterArm_actionID";
      if (!isNil "_ehID") then {
        [_unit, "DefaultAction", _ehID] call ace_common_fnc_removeActionEventHandler;
        _unit setVariable ["hct_masterArm_actionID", nil];
      };
      false
    };
    (weaponState [_vehicle, _turret]) params [["_vehicleWeapon", ""], ["_vehicleMuzzle", ""]];
    // Is FFV
    if (currentMuzzle _unit != _vehicleMuzzle) exitWith { false };

    // true blocks the shot
    !([_vehicle, _vehicleWeapon] call hct_h60_weapons_fnc_canFire)
  }, {}
] call ace_common_fnc_addActionEventHandler];
