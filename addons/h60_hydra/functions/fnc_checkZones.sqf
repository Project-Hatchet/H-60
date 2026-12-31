/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_checkZones
Description: Keeps a zoned rocket pod's loadout possible: rockets in zones B and E are taken off
    when their station has no zone A pod (fnc_looseZones). fnc_edenZones does it in the editor.
    Unlike the AH-64D, the two stations may hold different types in the same zone.
    Run every second for each H-60 where it is local (XEH_postInit). As on the
    AH-64D, pylons are changed only where the aircraft and the copilot's turret
    are local to one machine: with them on two, a change can be undone.
Parameters: _heli - The helicopter
Returns: Nothing
---------------------------------------------------------------------------- */
params ["_heli"];

private _mags = getPylonMagazines _heli;
if (count _mags < 6) exitWith {}; // no rocket zones on this aircraft
if ((_heli getVariable ["hct_h60_hydra_checkedPylons", []]) isEqualTo _mags) exitWith {};
if !(local _heli && {_heli turretLocal [0]}) exitWith {};

private _loose = [_mags] call hct_h60_hydra_fnc_looseZones;
{
    _heli setPylonLoadout [_x, "", false, []];
} forEach _loose;

if (_loose isNotEqualTo [] && {hasInterface}) then {
    systemChat localize "STR_hct_h60_hydra_ZonesCleared";
};

_heli setVariable ["hct_h60_hydra_checkedPylons", getPylonMagazines _heli];
