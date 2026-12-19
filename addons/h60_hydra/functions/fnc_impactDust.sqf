/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_impactDust
Description: Shows dust on this machine where a payload rocket hit something
    before its fuze went off, as it has no explosion.
Parameters: _pos - position ASL
Returns: Nothing
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
params ["_pos"];

if (!hasInterface) exitWith {};

private _dust = createVehicleLocal ["#particlesource", ASLToAGL _pos, [], 0, "CAN_COLLIDE"];
_dust setPosASL _pos;
_dust setParticleClass "hct_hydra_impactDust";
[{deleteVehicle _this}, _dust, 0.15] call CBA_fnc_waitAndExecute;
