/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_configDiff

Description:
    Lists every setting that differs between two config classes, subclasses included.

Parameters:
    _shipped - The class to compare against [Config]
    _live    - The class in use [Config]
    _skip    - Names to leave out, in lower case [Array]
    _path    - Name of the class so far, for the list [String, default ""]
    _extras  - Also list what only _live has [Boolean, default true]

Returns:
    [[setting, class it comes from], ...] [Array]
---------------------------------------------------------------------------- */
params ["_shipped", "_live", "_skip", ["_path", ""], ["_extras", true]];

private _read = {
    params ["_entry"];
    if (isNumber _entry) exitWith {getNumber _entry};
    if (isArray _entry) exitWith {getArray _entry};
    if (isText _entry) exitWith {getText _entry};
    configNull
};
//The class, up the inheritance, that holds the setting: that is the one the game knows the source of
private _holder = {
    params ["_class", "_name"];
    private _found = _class;
    while {!isNull _found && {(configProperties [_found, "true", false]) findIf {configName _x == _name} < 0}} do {
        _found = inheritsFrom _found;
    };
    [_found, _class] select (isNull _found)
};

private _diffs = [];
{
    private _name = configName _x;
    if (toLowerANSI _name in _skip) then {continue};
    private _entry = _live >> _name;
    if (_entry isEqualTo _x) then {continue}; //inherited as it is

    if (isClass _x && {isClass _entry}) then {
        _diffs append ([_x, _entry, _skip, _path + _name + "/"] call hct_h60_helisim_fnc_configDiff);
        continue;
    };
    if (isClass _x || {([_x] call _read) isNotEqualTo ([_entry] call _read)}) then {
        _diffs pushBack [_path + _name, [_live, _name] call _holder];
    };
} forEach (configProperties [_shipped, "true", true]);

if (_extras) then {
    {
        private _name = configName _x;
        if (isNull (_shipped >> _name) && {!(toLowerANSI _name in _skip)}) then {
            _diffs pushBack [_path + _name, [[_live, _name] call _holder, _x] select (isClass _x)];
        };
    } forEach (configProperties [_live, "true", true]);
};

_diffs
