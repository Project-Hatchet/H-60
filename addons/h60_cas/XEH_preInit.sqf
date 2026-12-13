#include "script_component.hpp"

ADDON = false;

hct_h60_cas_cautionsUnacked = 0;

#include "XEH_PREP.hpp"

// The aircraft's owner published new cautions (fnc_publishCautions): sent to the players aboard
["hct_h60_cas_cautionsChanged", {
    params ["_vehicle", "_state"];
    if (hasInterface && {_vehicle isEqualTo (vehicle player)}) then {
        [_vehicle, _state] call hct_h60_cas_fnc_syncCautions;
    };
}] call CBA_fnc_addEventHandler;
// MASTER CAUTION pressed (fnc_setMasterCaution): sent to the aircraft's owner
["hct_h60_cas_ack", { call hct_h60_cas_fnc_ackCautions }] call CBA_fnc_addEventHandler;

ADDON = true;
