/*
 * vtx_uh60_ground_fnc_perSecond
 *
 * handles occasional updates of data
 *
 * params (array)[(object) vehicle]
 */
params ["_vehicle"];

// The handle rests where HeliSim's parkBrake control is
if (_vehicle getVariable ["bmkhs_initialised", false]) then {
    private _brake = _vehicle getVariable "bmkhs_parkBrakeVal";
    if (abs ((_vehicle animationSourcePhase "Handle_wheelbrake") - _brake) > 0.02) then {
        _vehicle animateSource ["Handle_wheelbrake", _brake, 3];
    };
};
