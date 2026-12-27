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

//ERFS tank follows ERFS_show
private _erfs = (_heli animationSourcePhase "ERFS_show") >= 0.5;
if ((_heli getVariable ["bmkhs_erfsTankInstalled", false]) isNotEqualTo _erfs) then {
    _heli setVariable ["bmkhs_erfsTankInstalled", _erfs, true];
    //A tank comes aboard empty, and one taken off takes only its own fuel - the mains keep theirs
    [_heli] call hct_h60_helisim_fnc_erfsEmpty;
};

//An aircraft that spawns with the ERFS fitted starts with full mains and an empty ERFS, not at its
//heaviest. On the first frame, not at init: the editor's fuel setting arrives after init, and
//doing this at init left the aircraft full (tested 2026-12-27). Once per aircraft, whoever owns it
//then - the flag goes to every machine. Only from a full load: fuel a mission has already set is
//the mission's. A mission that wants the ERFS full sets hct_h60_helisim_spawnFuelSet true at init.
if !(_heli getVariable ["hct_h60_helisim_spawnFuelSet", false]) then {
    _heli setVariable ["hct_h60_helisim_spawnFuelSet", true, true];
    if (_erfs && {fuel _heli > 0.99}) then {
        [_heli] call hct_h60_helisim_fnc_erfsEmpty;
    };
};

//The ERFS transfers to both mains on its own while installed, until it is empty
if (_erfs && {!(_heli getVariable ["bmkhs_erfsTankXferOn", false])} && {(_heli getVariable ["bmkhs_erfsTankMass", 0]) > 0.5}) then {
    _heli setVariable ["bmkhs_erfsTankXferOn", true, true];
};

[_heli] call hct_h60_helisim_fnc_updateVisuals;
