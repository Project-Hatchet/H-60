/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_configEdits

Description:
    Walks through the subclasses of one of our config classes, all the way down, and lists
    the ones another addon edited or added.

Parameters:
    _config - The class [Config]
    _path   - Name of the class so far, for the list [String, default ""]
    _added  - Also list what others added [Boolean, default true]

Returns:
    [[setting, addons], ...] [Array]
---------------------------------------------------------------------------- */
params ["_config", ["_path", ""], ["_added", true]];

private _found = [];
{
    private _name = configName _x;
    private _key = toLowerANSI _name;

    //Liveries. Of the flight settings only the seats: fn_configRun compares the others by value
    if (_key == "texturesources" || {_path == "BMKHS_HeliSim/" && {_key != "seats"}}) then {continue};

    ([_x] call hct_h60_helisim_fnc_configOthers) params ["_others", "_ours"];

    if (_others isNotEqualTo [] && {!_ours}) then {
        //An extra action, radio or handler beside ours leaves ours as they are
        private _root = toLowerANSI ((_path splitString "/") param [0, _name]);
        if (_added && {!(_root in hct_h60_helisim_configHarmless)}) then {
            _found pushBack [_path + _name + " (added)", _others];
        };
        continue;
    };

    if (_others isNotEqualTo [] && {!([_x, _others] call hct_h60_helisim_fnc_configOnlyAdded)}) then {
        _found pushBack [_path + _name, _others];
    };
    _found append ([_x, _path + _name + "/", _added] call hct_h60_helisim_fnc_configEdits);
} forEach ("true" configClasses _config);

_found
