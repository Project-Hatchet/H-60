/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_perFrame

Description:
    Per-frame tick for one local H-60.

Parameters:
    _heli - The helicopter [Object]

Returns:
    Nothing
---------------------------------------------------------------------------- */
params ["_heli"];

[_heli] call hct_h60_helisim_fnc_updateLimits;
[_heli] call hct_h60_helisim_fnc_updateBackupPump;
[_heli] call bmkhs_fnc_coreUpdate;

//Core stops solving the systems of an aircraft that is shut down with no player aboard
//(the idle gate in bmkhs_fnc_coreUpdate), which is exactly when the accumulator's hand pump
//is worked. Solve them from here for as long as someone is pumping. The test below is
//Core's idle gate: keep the two the same, or the systems are solved twice a frame.
if ((_heli getVariable ["hct_h60_helisim_handPumpOn", false])
    && {((crew _heli) findIf {isPlayer _x}) < 0}
    && {((_heli getVariable "bmkhs_engState") findIf {_x != "OFF"}) < 0}
    && {(_heli getVariable "bmkhs_rtrRpm") <= 0.01}
    && {!(_heli getVariable "bmkhs_apuOn")}
    && {!(_heli getVariable "bmkhs_battBusOn")}) then {
    [_heli] call bmkhs_fnc_systemsUpdate;
};

//ERFS tank follows ERFS_show
private _erfs = (_heli animationSourcePhase "ERFS_show") >= 0.5;
if ((_heli getVariable ["bmkhs_erfsTankInstalled", false]) isNotEqualTo _erfs) then {
    _heli setVariable ["bmkhs_erfsTankInstalled", _erfs, true];
    //Re-share the fuel over the tanks now fitted - Core only re-syncs on a fuel change
    [_heli] call bmkhs_fnc_fuelSet;
};

//The ERFS transfers to both mains on its own while installed, until it is empty
if (_erfs && {!(_heli getVariable ["bmkhs_erfsTankXferOn", false])} && {(_heli getVariable ["bmkhs_erfsTankMass", 0]) > 0.5}) then {
    _heli setVariable ["bmkhs_erfsTankXferOn", true, true];
};

[_heli] call hct_h60_helisim_fnc_updateVisuals;
