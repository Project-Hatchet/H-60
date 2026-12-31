/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_looseZones
Description: Zone A carries the rocket pod, so rockets in zones B and E need a zone A pod on
    their station. Finds the ones without it: that station's zone A slot holds something else
    (a gun, Hellfires, a full 19-round pod) or nothing.
Parameters: _mags - The magazine in each pylon slot, "" for an empty one
Returns: The slots to empty, counted from 1
---------------------------------------------------------------------------- */
params ["_mags"];

private _loose = [];
{
    _x params ["_zoneA", "_zoneB", "_zoneE"];
    if (getNumber (configFile >> "CfgMagazines" >> (_mags param [_zoneA - 1, ""]) >> "hct_zonePod") != 1) then {
        _loose append ([_zoneB, _zoneE] select {(_mags param [_x - 1, ""]) != ""});
    };
} forEach [[1, 3, 5], [2, 4, 6]]; // left and right station, slots of zones A, B and E

_loose
