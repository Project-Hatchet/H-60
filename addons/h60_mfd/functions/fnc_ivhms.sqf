#include "\z\vtx\addons\uh60_mfd\script_component.hpp"
/*
 * hct_h60_mfd_fnc_ivhms
 */
params ["_vehicle"];
hct_h60_mfd_allowText = false;
{_vehicle setUserMFDValue [_x, 6]} forEach [USERMFDV_MFD1PAGE, USERMFDV_MFD2PAGE, USERMFDV_MFD3PAGE, USERMFDV_MFD4PAGE];
[_vehicle, ["startup", "b_batt1"], "ON"] call hct_interaction_fnc_scriptedInteract;


// 1 FRAMEWORK STATUS: ACTIVE
private _config = _vehicle getVariable "hct_config";
_vehicle setUserMFDText [USERMFDT_IVHMS_FRAMEWORK, if (isNil "_config") then [{"FRAMEWORK STATUS: NOT LOADED"}, {"FRAMEWORK STATUS: ACTIVE"}]];

// 2 AIRCRAFT: RUNNING
_vehicle setUserMFDText [USERMFDT_IVHMS_AIRCRAFT, if (isEngineOn _vehicle) then [{"AIRCRAFT: RUNNING"}, {"AIRCRAFT: OFF"}]];

// 3 UH-60M
private _vehicleConfig = configOf _vehicle;
private _name = getText (_vehicleConfig >> "displayName");
_vehicle setUserMFDText [USERMFDT_IVHMS_VEHICLE, format["%1 %2", _name, configName _vehicleConfig]];

// 4 DATE 2021/12/04 14:50Z
systemTimeUTC params ["_year", "_month", "_day", "_hour", "_minute", "_second", "_millisecond"];
private _timeStr = format["DATE %1/%2/%3 %4:%5Z", _year, _month, _day, _hour, _minute];
_vehicle setUserMFDText [USERMFDT_IVHMS_DATE, _timeStr];

// MODULES
private _modules = vehicle player getVariable ["hct_modules", []];
private _modulesText =_modules apply {(_x # 0) + (if (_x # 1) then [{"/ACT"},{"/STB"}])} joinString " | ";

// 5 MODULES1
_vehicle setUserMFDText [USERMFDT_IVHMS_MODULES1,_modulesText select [0,62]];
// 6 MODULES2
_vehicle setUserMFDText [USERMFDT_IVHMS_MODULES2,_modulesText select [62,62]];
// 7 MODULES3
_vehicle setUserMFDText [USERMFDT_IVHMS_MODULES3,_modulesText select [124,62]];

// 9 hct_DRIVER
_vehicle setUserMFDText [USERMFDT_IVHMS_CONFIG, if (isNil "_config") then {""} else {configName _config}];

// Product info
productVersion params ["_name", "_nameShort", "_version", "_build", "_branch", "", "_os", "_architecture"];
// 10 Arma3 207
_vehicle setUserMFDText [USERMFDT_IVHMS_GAME, format["%1 %2", _nameShort, _version]];
// 11 148579 Diag
_vehicle setUserMFDText [USERMFDT_IVHMS_BUILD, format["%1 %2", _build, _branch]];
// 12 Windows x64
_vehicle setUserMFDText [USERMFDT_IVHMS_OS, format["%1 %2", _os, _architecture]];


// 13 ACE
_vehicle setUserMFDText [USERMFDT_IVHMS_ACELABEL, "ACE"];
// 14 ACE Vers
_vehicle setUserMFDText [USERMFDT_IVHMS_ACEVER, getText (configFile >> "CfgPatches" >> "ACE_main" >> "versionStr")];
// 15 CBA
_vehicle setUserMFDText [USERMFDT_IVHMS_CBALABEL, "CBA"];
// 16 CBA Vers
_vehicle setUserMFDText [USERMFDT_IVHMS_CBAVER, getText (configFile >> "CfgPatches" >> "CBA_main" >> "versionStr")];

// H-60 CONFIG, two lines. The machine flying the aircraft is asked as well when it is not this one
_vehicle setVariable ["hct_h60_mfd_ownerConfig", nil];
[_vehicle] call FUNC(ivhmsConfig);
if (!local _vehicle) then {
    ["hct_h60_helisim_configAsk", [_vehicle, clientOwner], _vehicle] call CBA_fnc_targetEvent;
};

// MODS
private _mods = getLoadedModsInfo apply {((_x # 1) regexReplace ["\W",""]) select [0,15]} joinString "|";
// 17 MODS1
_vehicle setUserMFDText [USERMFDT_IVHMS_MODS1, _mods select [0,62]];
// 18 MODS2
_vehicle setUserMFDText [USERMFDT_IVHMS_MODS2, _mods select [62,62]];
// 19 MODS3
_vehicle setUserMFDText [USERMFDT_IVHMS_MODS3, _mods select [124,62]];
