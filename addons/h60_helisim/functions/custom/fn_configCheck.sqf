/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_configCheck

Description:
    Whether an H-60 class is as it shipped. Only reads and reports, it changes nothing.
    fn_configRun works it out in the background, once per class: ask again until it is in.

Parameters:
    _class - The aircraft's class name [String]

Returns:
    [areas that differ, addons it came from] - two lists of text, both empty as shipped.
    An empty array while it is not in yet [Array]
---------------------------------------------------------------------------- */
params ["_class"];

if (_class in hct_h60_helisim_configResults) exitWith {hct_h60_helisim_configResults get _class};

hct_h60_helisim_configQueue pushBackUnique _class;
if (scriptDone hct_h60_helisim_configScript) then {
    hct_h60_helisim_configScript = [] spawn hct_h60_helisim_fnc_configRun;
};

[]
