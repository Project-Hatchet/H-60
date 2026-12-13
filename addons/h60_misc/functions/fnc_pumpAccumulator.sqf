/*
 * Author: Riverman
 * Works the APU accumulator's hand pump from outside the aircraft, behind an ACE progress
 * bar. The pressure rises while the bar runs (the pump is the AccHandPump component in
 * hct_h60_helisim, run on the aircraft's owner from the name set here), so stopping early
 * keeps what was pumped.
 *
 * Arguments:
 * 0: The helicopter <OBJECT>
 * 1: The person pumping <OBJECT>
 *
 * Return Value:
 * Nothing
 *
 * Example:
 * [_target, _player] call hct_h60_misc_fnc_pumpAccumulator
 */
#define PUMP_FULL_SEC  90     // empty (the precharge) to full
#define PUMP_EMPTY_PSI 1650
#define PUMP_FULL_PSI  3000

params ["_vehicle", "_unit"];

// The bar lasts as long as the pressure still missing takes, plus the time the name needs
// to reach the aircraft's owner
private _psi  = _vehicle getVariable ["bmkhs_accHydPsi", PUMP_FULL_PSI];
private _time = 1 + PUMP_FULL_SEC * (linearConversion [PUMP_EMPTY_PSI, PUMP_FULL_PSI, _psi, 1, 0, true]);

_vehicle setVariable ["hct_h60_helisim_handPumper", _unit, true];

private _stop = {
    params ["_args"];
    _args params ["_vehicle", "_unit"];
    if ((_vehicle getVariable ["hct_h60_helisim_handPumper", objNull]) isEqualTo _unit) then {
        _vehicle setVariable ["hct_h60_helisim_handPumper", objNull, true];
    };
};

[
    _time,
    [_vehicle, _unit],
    _stop,
    _stop,
    localize "STR_hct_h60_misc_HandPumpingAccumulator",
    {
        params ["_args"];
        _args params ["_vehicle", "_unit"];
        // Stops if someone switches the power on
        alive _vehicle && {(_unit distance _vehicle) < 15}
        && {!(_vehicle getVariable ["bmkhs_battBusOn", false])}
        && {!(_vehicle getVariable ["bmkhs_dcBusOn", false])}
        && {!(_vehicle getVariable ["bmkhs_acBusOn", false])}
    }
] call ace_common_fnc_progressBar;
