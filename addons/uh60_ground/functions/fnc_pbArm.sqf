/*
 * vtx_uh60_ground_fnc_pbArm
 *
 * Arms the parking brake's slope hold for this machine when it is not
 * already running, on the vehicle OWNER. Called every second from fnc_perSecond, which is what quietly
 * re-arms it after locality changes (the 47G cab-PFH re-arm pattern).
 * Brake INPUT is not armed here: the Armakeybinds "Parking Brake" bind
 * calls fnc_pbToggle directly.
 *
 * params (array)[(object) vehicle]
 */
params ["_vehicle"];
if (local _vehicle && {!(_vehicle getVariable ["vtx_uh60_ground_pbHoldOn", false])}) then {
    _vehicle setVariable ["vtx_uh60_ground_pbHoldOn", true];
    [_vehicle] call vtx_uh60_ground_fnc_pbHoldTick;
};
