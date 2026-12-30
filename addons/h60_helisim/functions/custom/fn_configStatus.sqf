/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_configStatus

Description:
    fn_configCheck for one aircraft, plus whether HeliSim started on it on this machine.

Parameters:
    _heli - The helicopter [Object]

Returns:
    [areas that differ, addons it came from], or an empty array while it is not in yet -
    see fn_configCheck [Array]
---------------------------------------------------------------------------- */
params ["_heli"];

private _result = +([typeOf _heli] call hct_h60_helisim_fnc_configCheck);
if (_result isNotEqualTo [] && {!(_heli getVariable ["bmkhs_initialised", false])}) then {
    (_result # 0) pushBack "HELISIM NOT RUNNING";
};

_result
