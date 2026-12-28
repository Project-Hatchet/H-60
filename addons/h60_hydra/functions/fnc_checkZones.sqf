/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_checkZones
Description: Keeps a zoned rocket pod's loadout possible. Zone A carries the pod,
    so rockets in zones B and E are taken off when their station's zone A slot
    holds anything else (a gun, Hellfires, a full 19-round pod) or nothing.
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

private _cleared = false;
{
    _x params ["_zoneA", "_zoneB", "_zoneE"];
    if (getNumber (configFile >> "CfgMagazines" >> (_mags # (_zoneA - 1)) >> "hct_zonePod") != 1) then {
        {
            if (_mags # (_x - 1) != "") then {
                _heli setPylonLoadout [_x, "", false, []];
                _cleared = true;
            };
        } forEach [_zoneB, _zoneE];
    };
} forEach [[1, 3, 5], [2, 4, 6]]; // left and right station, slots of zones A, B and E

if (_cleared && {hasInterface}) then {
    systemChat localize "STR_hct_h60_hydra_ZonesCleared";
};

_heli setVariable ["hct_h60_hydra_checkedPylons", getPylonMagazines _heli];
