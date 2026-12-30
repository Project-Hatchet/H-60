#include "\z\vtx\addons\uh60_mfd\script_component.hpp"
/*
 * hct_h60_mfd_fnc_ivhmsConfig
 *
 * Writes the two H-60 CONFIG lines of the IVHMS page: whether the aircraft is as it shipped,
 * on this machine and on the one that flies it. That one's answer is on the vehicle once in.
 *
 * params [vehicle]
 */
params ["_vehicle"];

// The answers can come in after the page was left
if (hct_h60_mfd_allowText || {_vehicle isNotEqualTo (vehicle player)}) exitWith {};

private _result = [_vehicle] call hct_h60_helisim_fnc_configStatus;
if (_result isEqualTo []) exitWith {
    _vehicle setUserMFDValue [USERMFDV_IVHMSMODIFIED, 0];
    _vehicle setUserMFDText [USERMFDT_IVHMS_INTEGRITY1, "H-60 CONFIG: CHECKING"];
    _vehicle setUserMFDText [USERMFDT_IVHMS_INTEGRITY2, ""];
    [
        {([_this # 0] call hct_h60_helisim_fnc_configStatus) isNotEqualTo []},
        {_this call hct_h60_mfd_fnc_ivhmsConfig},
        [_vehicle],
        120
    ] call CBA_fnc_waitUntilAndExecute;
};

_result params ["_areas", "_addons"];
(_vehicle getVariable ["hct_h60_mfd_ownerConfig", [[], []]]) params ["_ownerAreas", "_ownerAddons"];
{_areas pushBackUnique _x} forEach _ownerAreas;
{_addons pushBackUnique _x} forEach _ownerAddons;

// A line holds 62 characters. What does not fit is counted: the RPT has all of it
private _fit = {
    params ["_start", "_list", "_separator"];
    private _line = _start + (_list # 0);
    {
        private _longer = _line + _separator + _x;
        if (count _longer > 58) exitWith {_line = format ["%1 +%2", _line, count _list - 1 - _forEachIndex]};
        _line = _longer;
    } forEach (_list select [1]);
    _line select [0, 62]
};

private _status = "H-60 CONFIG: STANDARD";
private _source = "";
if (_areas isNotEqualTo []) then {
    _status = ["H-60 CONFIG: MODIFIED - ", _areas, " / "] call _fit;
    _source = switch (count _addons) do {
        case 0: {"SOURCE UNKNOWN"};
        case 1: {["BY: ", _addons, ""] call _fit};
        default {["SOURCES: ", _addons, ", "] call _fit};
    };
};
_vehicle setUserMFDValue [USERMFDV_IVHMSMODIFIED, parseNumber (_areas isNotEqualTo [])];
_vehicle setUserMFDText [USERMFDT_IVHMS_INTEGRITY1, _status];
_vehicle setUserMFDText [USERMFDT_IVHMS_INTEGRITY2, toUpperANSI _source];
