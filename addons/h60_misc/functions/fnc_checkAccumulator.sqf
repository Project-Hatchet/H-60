/*
 * Author: Riverman
 * Reads the APU accumulator's pressure gauge, from outside the aircraft or from a cabin
 * seat, and shows it as a hint.
 *
 * Arguments:
 * 0: The helicopter <OBJECT>
 *
 * Return Value:
 * Nothing
 *
 * Example:
 * [_target] call hct_h60_misc_fnc_checkAccumulator
 */
params ["_vehicle"];

private _psi = _vehicle getVariable ["bmkhs_accHydPsi", 0];

// To the 10 psi below, so the gauge never reads enough for a start when it is not
[format [localize "STR_hct_h60_misc_AccumulatorPressure", 10 * floor (_psi / 10)]] call ace_common_fnc_displayTextStructured;
