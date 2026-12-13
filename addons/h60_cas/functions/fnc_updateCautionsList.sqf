/*
 * hct_h60_cas_fnc_updateCautionsList
 *
 * Redraws the EICAS caution / advisory boxes. Kept under its old name for the callers that
 * know it (and the vtx_ alias); the work is in fnc_drawBoxes.
 *
 * params (array)[(object) vehicle]
 */

params ["_vehicle"];

[_vehicle] call hct_h60_cas_fnc_drawBoxes;
