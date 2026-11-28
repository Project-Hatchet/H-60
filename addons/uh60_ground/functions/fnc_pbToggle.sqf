/*
 * vtx_uh60_ground_fnc_pbToggle
 *
 * The "Parking Brake" bind. HeliSim's parkBrake control is the truth: the
 * bind steps it, and the handle follows the control (uh60_helisim
 * XEH_preInit, controlMoved) - as it does after a click on the handle.
 * The slope hold reads the handle.
 *
 * params (array)[(object) vehicle]
 */
params ["_vehicle"];
if (isNull _vehicle || {!alive _vehicle}) exitWith {};
//Core's controlSet runs where the aircraft is local
if (local _vehicle) then {
    ["parkBrake", "+1", _vehicle] call bmkhs_fnc_controlSet;
} else {
    ["vtx_uh60_helisim_controlSet", ["parkBrake", "+1", _vehicle], _vehicle] call CBA_fnc_targetEvent;
};
