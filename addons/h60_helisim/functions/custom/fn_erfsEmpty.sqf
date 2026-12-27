/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_erfsEmpty

Description:
    Empties the ERFS tank and leaves the main tanks holding what they hold, on the
    aircraft's owner.

    Arma knows one fuel fraction for the whole aircraft, and Core's bmkhs_fnc_fuelSet
    shares it over every fitted tank by capacity. This keeps the fuel as kilograms per
    tank instead, and then sets Arma's fraction to agree with the tanks, so Core sees no
    fuel change and does not share it out again.

    Used when the aircraft spawns with the tank fitted, and when the tank is fitted or
    removed: a tank comes aboard empty, and one taken off leaves the mains alone.

Parameters:
    _heli - The helicopter [Object]

Returns:
    Nothing
---------------------------------------------------------------------------- */
params ["_heli"];

if (!local _heli) exitWith {};

_heli setVariable ["bmkhs_erfsTankMass", 0];

//Capacity and load over the tanks fitted now - the rule bmkhs_fnc_fuelSet uses. The tanks are
//the three helisim_fuel.hpp declares; the H-60 declares no aux tanks.
private _totMass = (_heli getVariable "bmkhs_no1TankMass") + (_heli getVariable "bmkhs_no2TankMass");
private _maxMass = (_heli getVariable "bmkhs_no1TankMax")  + (_heli getVariable "bmkhs_no2TankMax");
if (_heli getVariable "bmkhs_erfsTankInstalled") then {
    _maxMass = _maxMass + (_heli getVariable "bmkhs_erfsTankMax");
};

if (_maxMass <= 0) exitWith {};

_heli setVariable ["bmkhs_totFuelMass",    _totMass];
_heli setVariable ["bmkhs_maxTotFuelMass", _maxMass];
_heli setFuel (_totMass / _maxMass);
