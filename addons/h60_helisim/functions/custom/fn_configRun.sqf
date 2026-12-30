/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_configRun

Description:
    Works out the aircraft classes fn_configCheck was asked for, and writes each to the RPT.
    To be spawned: it goes through a few thousand config classes.

    An aircraft differs from what shipped when
    - a flight setting is not the value in hct_h60_shippedConfig,
    - another addon edited any other part of our classes, weapons or ammunition,
    - another addon replaced one of our functions or event handlers, or one of Core's,
    - it is someone else's aircraft built on ours, with more changed than its looks.
    No addon is looked for by name. The game is asked who edited what.

Parameters:
    None

Returns:
    Nothing
---------------------------------------------------------------------------- */

//What does not depend on the aircraft, once: weapons, ammunition, functions and event handlers
if (isNil "hct_h60_helisim_configShared") then {
    private _shared = [];
    {
        private _root = _x;
        private _config = configFile >> _root;
        for "_i" from 0 to (count _config - 1) do {
            private _entry = _config select _i;
            private _name = configName _entry;
            if (isClass _entry && {(toLowerANSI _name select [0, 4]) in ["hct_", "vtx_"]}) then {
                ([_entry] call hct_h60_helisim_fnc_configOthers) params ["_others", "_ours"];
                if (_ours) then {
                    private _path = _root + "/" + _name;
                    if (_others isNotEqualTo [] && {!([_entry, _others] call hct_h60_helisim_fnc_configOnlyAdded)}) then {
                        _shared pushBack ["WEAPONS", _path, _others];
                    };
                    {
                        _shared pushBack ["WEAPONS", _x # 0, _x # 1];
                    } forEach ([_entry, _path + "/"] call hct_h60_helisim_fnc_configEdits);
                };
            };
        };
    } forEach ["CfgWeapons", "CfgMagazines", "CfgAmmo"];

    //A function is ours or Core's when its file is. One that only another addon declares replaces nothing.
    {
        _x params ["_project", "_root"];
        {
            private _category = _x;
            {
                private _own = getText (_x >> "file");
                private _file = toLowerANSI ([_own, getText (_category >> "file")] select (_own == ""));
                ([[_x, _category] select (_own == "")] call hct_h60_helisim_fnc_configOthers) params ["_others", "_ours"];
                if (_ours && {!((_file find _root) in [0, 1])}) then {
                    _shared pushBack ["FUNCTIONS", configName _x, _others];
                };
            } forEach ("true" configClasses _category);
        } forEach ("true" configClasses (configFile >> "CfgFunctions" >> _project));
    } forEach [
        ["bmkhs_helisim_project", "bmkhs_helisim\"],
        ["hct_h60_helisim_project", "z\vtx\addons\uh60_helisim\"]
    ];

    {
        private _root = format ["Extended_%1_EventHandlers", _x];
        {
            _shared pushBack ["FUNCTIONS", _x # 0, _x # 1];
        } forEach ([configFile >> _root, _root + "/", false] call hct_h60_helisim_fnc_configEdits);
    } forEach ["PreStart", "PreInit", "PostInit", "Init", "GetIn", "TurnOut"];

    hct_h60_helisim_configShared = _shared;
};

while {hct_h60_helisim_configQueue isNotEqualTo []} do {
    private _class = hct_h60_helisim_configQueue # 0;
    private _start = diag_tickTime;
    private _aircraft = configFile >> "CfgVehicles" >> _class;
    private _found = +hct_h60_helisim_configShared; //[area, setting, addons]
    private _notes = [];
    private _add = {
        params ["_setting", "_others"];
        if (_found findIf {(_x # 1) == _setting} < 0) then {
            _found pushBack [[_setting] call hct_h60_helisim_fnc_configArea, _setting, _others];
        };
    };

    //The flight settings, by value. Each variant has its own seats.
    {
        _x params ["_setting", "_holder"];
        [_setting, ([_holder] call hct_h60_helisim_fnc_configOthers) # 0] call _add;
    } forEach ([configFile >> "hct_h60_shippedConfig", _aircraft, ["seats", "numseats"], "", false] call hct_h60_helisim_fnc_configDiff);

    //Everything else, for the class and each one it is built on
    private _config = _aircraft;
    private _isBase = false;
    while {!isNull _config && {!_isBase}} do {
        private _name = configName _config;
        _isBase = _name == hct_h60_helisim_baseClass;
        ([_config] call hct_h60_helisim_fnc_configOthers) params ["_others", "_ours"];

        if (_ours) then {
            if !(_name in hct_h60_helisim_configEditsOf) then {
                hct_h60_helisim_configEditsOf set [_name, [_config] call hct_h60_helisim_fnc_configEdits];
            };
            {_x call _add} forEach (hct_h60_helisim_configEditsOf get _name);

            if (_others isNotEqualTo [] && {!([_config, _others] call hct_h60_helisim_fnc_configOnlyAdded)}) then {
                //The game does not say which value was edited. With textures of someone else on it, it was a livery
                private _isLivery = (getArray (_config >> "hiddenSelectionsTextures") + getArray (_config >> "hiddenSelectionsMaterials")) findIf {
                    private _file = toLowerANSI _x;
                    _file != "" && {(["#", "z\vtx\", "\z\vtx\", "a3\", "\a3\"] findIf {(_file find _x) == 0}) < 0}
                } >= 0;
                _isLivery = _isLivery || {(getArray (_config >> "textureList")) findIf {
                    _x isEqualType "" && {(([_config >> "TextureSources" >> _x] call hct_h60_helisim_fnc_configOthers) # 0) isNotEqualTo []}
                } >= 0};
                if (_isLivery) then {
                    _notes pushBack format ["livery on %1, edited by %2", _name, _others joinString ", "];
                } else {
                    //Nothing to add when the flight settings above already say what they edited here
                    private _known = [];
                    {
                        if !("/" in (_x # 1)) then {_known append (_x # 2)};
                    } forEach (_found select {(_x # 0) != "FUNCTIONS"});
                    if (_others - _known isNotEqualTo []) then {[_name, _others] call _add};
                };
            };
        } else {
            //Someone else's aircraft, built on ours
            _notes pushBack format ["%1 is an aircraft of %2", _name, _others joinString ", "];
            {
                [_x # 0, _others] call _add;
            } forEach ([inheritsFrom _config, _config, hct_h60_helisim_configLooks] call hct_h60_helisim_fnc_configDiff);
        };
        _config = inheritsFrom _config;
    };

    private _areas = [];
    private _addons = [];
    {
        _x params ["_area", "", "_others"];
        _areas pushBackUnique _area;
        {_addons pushBackUnique _x} forEach _others;
    } forEach _found;

    diag_log text format ["[H-60] Config check, %1: %2 (%3 s)", _class, ["MODIFIED", "STANDARD"] select (_found isEqualTo []), (diag_tickTime - _start) toFixed 2];
    {diag_log text ("[H-60]   Note: " + _x)} forEach _notes;
    {
        _x params ["_area", "_setting", "_others"];
        if (_forEachIndex == 40) exitWith {diag_log text format ["[H-60]   and %1 more", count _found - 40]};
        diag_log text format ["[H-60]   %1: %2, edited by %3", _area, _setting, [_others joinString ", ", "unknown"] select (_others isEqualTo [])];
    } forEach _found;

    hct_h60_helisim_configResults set [_class, [_areas, _addons]];
    hct_h60_helisim_configQueue deleteAt 0;
};
