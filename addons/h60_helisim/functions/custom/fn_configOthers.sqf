/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_configOthers

Description:
    Asks the game which addons edited a config class, and splits off our own. The game only
    credits an addon to the class it changed something in, not to the classes around it.

Parameters:
    _config - The class [Config]

Returns:
    [addons that are not ours [Array], ours are among the rest [Boolean]]
---------------------------------------------------------------------------- */
params ["_config"];

private _all = configSourceAddonList _config;
private _others = _all select {
    private _addon = toLowerANSI _x;
    //The last one is an old name of ours that h60_compat_vtx keeps
    (["hct_", "vtx_", "bmkhs_", "usaf_hatchet_aar"] findIf {(_addon find _x) == 0}) < 0
};

[_others, count _others < count _all]
