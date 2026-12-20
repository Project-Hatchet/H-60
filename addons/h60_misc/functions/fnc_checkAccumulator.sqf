/*
 * Author: Riverman
 * Reads the APU accumulator's pressure gauge from outside the aircraft and shows it as a
 * hint, with whether it is enough to turn the APU over.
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
#define START_PSI 2400  // the Accumulator component's startAbove, hct_h60_helisim helisim_components.hpp

params ["_vehicle"];

private _psi = _vehicle getVariable ["bmkhs_accHydPsi", 0];
private _verdict = localize (["STR_hct_h60_misc_AccumulatorStartLow", "STR_hct_h60_misc_AccumulatorStartOk"] select (_psi >= START_PSI));

// To the 10 psi below, so the gauge never reads enough when it is not
[
    format ["%1<br/>%2", format [localize "STR_hct_h60_misc_AccumulatorPressure", 10 * floor (_psi / 10)], _verdict],
    2
] call ace_common_fnc_displayTextStructured;
