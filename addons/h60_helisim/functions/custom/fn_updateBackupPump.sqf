/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_updateBackupPump

Description:
    Runs the backup hydraulic pump as its AUTO logic does (TM 1-1520-280-10, 2-38 and 2-66),
    on the aircraft's owner. The pump itself is the BackupPump component, which needs AC
    power; this sets its gate, hct_h60_helisim_backupPumpCmd.

    It runs from the APU accumulator's pressure switch reading low until the accumulator is
    full again, and for as long as a No. 1 or No. 2 pump that should be turning has lost
    pressure.

    The hand pump, hct_h60_helisim_handPumpOn, works while the person named in
    hct_h60_helisim_handPumper is alive and beside the aircraft.

    Also opens the accumulator into an APU start it has too little pressure for (its gate,
    hct_h60_helisim_accDump): Core spends the charge only on a start that works, so this
    spends what is left on one that does not.

Parameters:
    _heli - The helicopter [Object]

Returns:
    Nothing
---------------------------------------------------------------------------- */
#define ACCUM_LOW_PSI 2600    //the accumulator's pressure switch - APU ACCUM LOW, the ACC LOW lamp
#define ACCUM_FULL_PSI 2995   //recharged - the pump stops
#define HYD_LOW_PSI   2000    //the transfer modules' pressure switches
#define ACCUM_DUMP_SEC 3      //longer than the accumulator's emerDischarge takes to empty it
#define HAND_PUMP_RANGE 15    //m, how far the person pumping may be from the aircraft

params ["_heli"];

//APU CONT on with too little in the accumulator: the start fails and takes what there was
private _startFailed = (_heli getVariable ["bmkhs_apuBtnOn", false]) && {!(_heli getVariable ["bmkhs_accHydPsiStartOk", true])};
if (_startFailed isNotEqualTo (_heli getVariable ["hct_h60_helisim_apuStartFailed", false])) then {
    _heli setVariable ["hct_h60_helisim_apuStartFailed", _startFailed];
    if (_startFailed) then { _heli setVariable ["hct_h60_helisim_accDumpUntil", CBA_missionTime + ACCUM_DUMP_SEC] };
};
private _dump = CBA_missionTime < (_heli getVariable ["hct_h60_helisim_accDumpUntil", -1]);
if (_dump isNotEqualTo (_heli getVariable ["hct_h60_helisim_accDump", false])) then {
    _heli setVariable ["hct_h60_helisim_accDump", _dump];
};

//The accumulator's recharge cycle: latched by its pressure switch, cleared once it is full.
//Shared with every crew: APU ACCUM LOW and the ACC LOW lamp read it, so they go out when
//the backup pump stops and not part-way through the recharge
private _accPsi   = _heli getVariable ["bmkhs_accHydPsi", 3000];
private _recharge = _heli getVariable ["hct_h60_helisim_accRecharge", false];
private _want     = [_recharge && {_accPsi < ACCUM_FULL_PSI}, true] select (_accPsi < ACCUM_LOW_PSI);
if (_want isNotEqualTo _recharge) then {
    _recharge = _want;
    _heli setVariable ["hct_h60_helisim_accRecharge", _recharge, true];
};

//The main pumps are expected once the accessory drive is turning, or in flight - as the
//HYD PUMP cautions read them
private _cmd = _recharge;
if (!_cmd) then {
    private _expected = !([_heli] call bmkhs_fnc_stateOnGround)
                     || {([_heli, "ACCESSORY_DRIVE"] call bmkhs_fnc_systemCircuit) >= 0.85};
    _cmd = _expected && {(_heli getVariable ["bmkhs_priHydPsi", 0]) < HYD_LOW_PSI
                      || {(_heli getVariable ["bmkhs_utilHydPsi", 0]) < HYD_LOW_PSI}};
};

if (_cmd isNotEqualTo (_heli getVariable ["hct_h60_helisim_backupPumpCmd", false])) then {
    _heli setVariable ["hct_h60_helisim_backupPumpCmd", _cmd];
};

//Someone working the hand pump. Read from the person, so it stops if they die or disconnect
private _pumper   = _heli getVariable ["hct_h60_helisim_handPumper", objNull];
private _handPump = alive _pumper && {(_pumper distance _heli) < HAND_PUMP_RANGE};
if (_handPump isNotEqualTo (_heli getVariable ["hct_h60_helisim_handPumpOn", false])) then {
    _heli setVariable ["hct_h60_helisim_handPumpOn", _handPump];
};
