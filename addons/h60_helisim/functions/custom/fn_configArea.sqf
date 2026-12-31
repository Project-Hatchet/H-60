/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_configArea

Description:
    The part of the aircraft a setting belongs to, as the IVHMS page names it.

Parameters:
    _setting - Where the setting is, subclasses separated by / [String]

Returns:
    Name of the area [String]
---------------------------------------------------------------------------- */
params ["_setting"];

private _path = toLowerANSI _setting;
private _area = "AIRCRAFT";
{
    _x params ["_name", "_words"];
    if (_words findIf {_x in _path} >= 0) exitWith {_area = _name};
} forEach [
    //First match counts, so the narrow ones come first
    ["ENGINES",    ["bmkhs_helisim/engines"]],
    ["FLT MODEL",  ["bmkhs_helisim", "forcecoef", "bodyfrictioncoef", "fuelconsumptionrate"]],
    ["HOIST",      ["hoist", "fries", "slingload"]],
    ["SENSORS",    ["sensor", "flir", "pilotcamera", "radar"]],
    ["COCKPIT",    ["mfd", "hct_driver", "hct_copilot", "viewpilot", "hdts", "useractions"]],
    ["WEAPONS",    ["weapon", "magazine", "ammo", "pylon", "minigun", "memorypointcm"]],
    ["SEATS",      ["turret", "seat", "cargo", "getin", "transportsoldier"]],
    ["DAMAGE",     ["hitpoints", "damage", "armor"]],
    ["SOUNDS",     ["sound"]],
    ["ANIMATIONS", ["animation"]]
];

_area
