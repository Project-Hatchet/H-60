/* ----------------------------------------------------------------------------
Function: hct_h60_helisim_fnc_configOnlyAdded

Description:
    Whether other addons are credited to a class just for the subclasses they added to it.

Parameters:
    _config - The class [Config]
    _others - The addons that are not ours, from fn_configOthers [Array]

Returns:
    True when every one of them added a subclass of its own [Boolean]
---------------------------------------------------------------------------- */
params ["_config", "_others"];

private _adders = [];
{
    ([_x] call hct_h60_helisim_fnc_configOthers) params ["_from", "_ours"];
    if (!_ours) then {_adders append _from};
} forEach ("true" configClasses _config);

(_others - _adders) isEqualTo []
