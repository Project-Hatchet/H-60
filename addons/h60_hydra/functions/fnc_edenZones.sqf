/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_edenZones
Description: fnc_checkZones for the Eden editor, on the loadout saved in the mission. The editor
    lists each pylon slot by itself, so it still offers rockets for zones B and E without a zone A
    pod; they are taken off here. Run when an aircraft's attributes are confirmed (XEH_preInit), and
    for every aircraft when a mission is opened (XEH_preInit), saved or previewed (Cfg3DEN.hpp).
Parameters: _heli - The helicopter, or nothing for every one in the mission
Returns: Nothing
---------------------------------------------------------------------------- */
params [["_heli", objNull, [objNull]]];

if (!is3DEN) exitWith {};

private _helis = if (isNull _heli) then {all3DENEntities param [0, []]} else {[_heli]};
private _changed = false;
{
    // Each slot's magazine, "" if empty, then ";". A slot given to a turret has its path after
    // the magazine: "mag;mag[0];;mag;". Not set until the loadout has been changed.
    private _pylons = (_x get3DENAttribute "pylons") param [0, ""];
    if !(_pylons isEqualType "" && {_pylons != ""}) then {continue};

    // splitString drops empty entries, so each is given a space first
    private _slots = ((_pylons regexReplace [";/g", " ;"]) splitString ";") apply {trim _x};
    private _loose = [_slots apply {(_x splitString "[") param [0, ""]}] call hct_h60_hydra_fnc_looseZones;
    if (_loose isEqualTo []) then {continue};

    {_slots set [_x - 1, ""]} forEach _loose;
    _x set3DENAttribute ["pylons", (_slots joinString ";") + ";"];
    _changed = true;
} forEach (_helis select {_x isKindOf "hct_H60_base"});

if (_changed) then {
    [localize "STR_hct_h60_hydra_ZonesCleared", 1, 8] call BIS_fnc_3DENNotification;
};
