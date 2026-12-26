#include "script_component.hpp"
/*
 * hct_h60_cas_fnc_perSecond
 *
 * The caution system's once-a-second update, on every crew machine. The cautions are worked
 * out by the aircraft's owner alone and published on the aircraft; every machine, the
 * owner's included, shows what was published.
 *
 * params (array)[(object) vehicle]
 */
params ["_vehicle"];

[_vehicle] call hct_h60_cas_fnc_updateCautionPanel;

if (local _vehicle) then {
    [_vehicle] call hct_h60_cas_fnc_updateCautions;
} else {
    // Should the aircraft become ours, start again from what its owner published
    _vehicle setVariable ["hct_h60_cas_authority", false];
};
// The owner's change comes by event; this catches whatever the event missed
[_vehicle, _vehicle getVariable ["hct_h60_cas_published", [0, [], []]]] call hct_h60_cas_fnc_syncCautions;

// Failures other MFD pages read, each in its own slot. From the aircraft's damage, which
// every machine has. A failed FLIR has no caution: its page shows it. The stations have
// none either: only their red crosses on the FLIR weapons page
private _values = getUserMFDValue _vehicle;
{
    _x params ["_slot", "_on"];
    private _value = parseNumber _on;
    if ((_values param [_slot, 0]) != _value) then { _vehicle setUserMFDValue [_slot, _value] };
} forEach [
    [USERMFDV_CMWSFAIL,  (_vehicle getHitPointDamage "hitRWR") > 0.5],
    [USERMFDV_FLIRFAIL,  (_vehicle getHitPointDamage "FlirHit") > 0.5],
    [USERMFDV_STNHANGL,  (_vehicle getHitPointDamage "WingStoreL") > 0.3],
    [USERMFDV_STNHANGR,  (_vehicle getHitPointDamage "WingStoreR") > 0.7]
];

[_vehicle] call hct_h60_cas_fnc_updateAdvisories;

// The CAS window shares its text with the IVHMS page, and other modules zero its values on
// their own setup: put right whatever they left
[_vehicle] call hct_h60_cas_fnc_updateOverlayList;
