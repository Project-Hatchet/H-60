hct_h60_helisim_baseClass = getText (configFile >> "CfgPatches" >> "hct_h60_helisim" >> "bmkhsBaseClass");

//FMC input from a machine that doesn't own the aircraft. Control moves are Core's: bmkhs_fnc_controlCrewSet
["hct_h60_helisim_fmcInput", {_this call hct_h60_helisim_fnc_fmcInput}] call CBA_fnc_addEventHandler;

//The config check of the IVHMS page (fn_configCheck, fn_configRun)
hct_h60_helisim_configResults = createHashMap;
hct_h60_helisim_configEditsOf = createHashMap;
hct_h60_helisim_configQueue = [];
hct_h60_helisim_configScript = scriptNull;
//Lists that others may add to without changing what is ours
hct_h60_helisim_configHarmless = ["useractions", "attributes", "eventhandlers", "acreracks", "acreintercoms", "ace_actions", "ace_selfactions"];
//What someone else's aircraft, built on ours, may have of its own: its looks, name, side, default fit and cargo
hct_h60_helisim_configLooks = hct_h60_helisim_configHarmless + [
    "hiddenselectionstextures", "hiddenselectionsmaterials", "texturelist", "texturesources", "animationlist", "animationsources", "damage",
    "displayname", "displaynameshort", "descriptionshort", "author", "authors", "dlc", "picture", "icon", "editorpreview",
    "editorcategory", "editorsubcategory", "category", "vehicleclass", "scope", "scopecurator", "scopearsenal", "forceingarage", "_generalmacro",
    "side", "faction", "crew", "typicalcargo", "transportitems", "transportmagazines", "transportweapons", "transportbackpacks"
];
//The aircraft flies on its owner's machine, so that one is asked too, and answers when it has it
["hct_h60_helisim_configAsk", {
    [
        {([_this # 0] call hct_h60_helisim_fnc_configStatus) isNotEqualTo []},
        {
            params ["_heli", "_client"];
            ["hct_h60_helisim_configAnswer", [_heli, [_heli] call hct_h60_helisim_fnc_configStatus], _client] call CBA_fnc_ownerEvent;
        },
        _this,
        120
    ] call CBA_fnc_waitUntilAndExecute;
}] call CBA_fnc_addEventHandler;
["hct_h60_helisim_configAnswer", {
    params ["_heli", "_result"];
    _heli setVariable ["hct_h60_mfd_ownerConfig", _result];
    [_heli] call hct_h60_mfd_fnc_ivhmsConfig;
}] call CBA_fnc_addEventHandler;

//FD panel knobs - {animation source, target units per phase, range, Core's value action, step}
hct_h60_helisim_fdKnobs = createHashMapFromArray [
    ["ralt", ["FD_1_ROT", 100,  1000,  "bmkhs_fdRaltTarget", 10]],
    ["altp", ["FD_2_ROT", 1000, 20000, "bmkhs_fdAltpTarget", 100]],
    ["alt",  ["FD_3_ROT", 1000, 20000, "bmkhs_fdAltTarget", 100]],
    ["ias",  ["FD_4_ROT", 100,  200,   "bmkhs_fdIasTarget", 10]],
    ["hdg",  ["FD_5_ROT", 36,   360,   "bmkhs_fdHdgTarget", 1]]
];
//FD mode lights - the panel's texture selection for each mode
hct_h60_helisim_fdLights = createHashMapFromArray [
    ["ralt", 3], ["altp", 4], ["alt", 5], ["ias", 6], ["hdg", 7], ["nav", "emmisive_fms"], ["hvr", "emmisive_hvr"]
];

//Engine and APU sound
["hct_h60_helisim_playEngineSound", {
    if (isDedicated) exitWith {};
    _this call hct_h60_sounds_fnc_PlayEngineGlobal;
}] call CBA_fnc_addEventHandler;
["hct_h60_helisim_playAPUSound", {
    if (isDedicated) exitWith {};
    _this call hct_h60_sounds_fnc_PlayAPUGlobal;
}] call CBA_fnc_addEventHandler;

[hct_h60_helisim_baseClass, {
    params ["_heli", "_event", ["_data", []]];

    switch (_event) do {
        case "fdModeChanged": {
            _data params ["_mode", "_on"];
            _heli setObjectTextureGlobal [hct_h60_helisim_fdLights get _mode, ["", "#(rgb,8,8,3)color(0,1,0,1)"] select _on];
        };

        case "apuStateChanged": {
            _heli animateSource ["APUOn",[0, 1] select (_heli getVariable ["bmkhs_apuOn", false]), true];
        };

        case "controlMoved": {
            //Hatchet animates the cockpit on a click - see docs/HATCHET.md. The parking brake
            //handle is moved from here, so Core's bind, a click and the other seat all leave it where Core has it.
            _data params ["_name", "_idx", "_prevIdx", "_value", "_posName"];

            switch (_name) do {
                case "parkBrake": {
                    //3 is the handle's animSpeed in the Hatchet interaction
                    _heli animateSource ["Handle_wheelbrake", _value, 3];
                    [_heli, true, ["OFF", "ON"] select (_value > 0.5)] call hct_h60_ground_fnc_wheelBrakes;
                };
                case "apuBtn": {
                    ["hct_h60_helisim_playAPUSound", [_heli, _value > 0]] call CBA_fnc_globalEvent;
                };
            };
        };
    };
}] call bmkhs_fnc_utilNotifyRegister;

//Core runs every local H-60, crewed or not.
hct_h60_helisim_frameHandler = addMissionEventHandler ["EachFrame", {
    {
        if (alive _x && {_x getVariable ["bmkhs_initialised", false]}) then {
            [_x] call hct_h60_helisim_fnc_perFrame;
        };
    } forEach (vehicles select {local _x && {_x isKindOf hct_h60_helisim_baseClass}});

    //Cockpit displays for the player's own H-60, local or not
    private _heli = vehicle player;
    if (_heli isKindOf hct_h60_helisim_baseClass && {_heli getVariable ["bmkhs_initialised", false]}) then {
        [_heli] call hct_h60_helisim_fnc_updateCockpit;
    };
}];
