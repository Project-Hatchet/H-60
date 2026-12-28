#include "script_component.hpp"

// Loadouts change with no event to hang this on (Zeus, ACE pylons, scripts), so it is polled.
// Skipped while the crews take their seats at a multiplayer start: a pylon change then can
// empty the pylons (seen on the AH-64D).
[{
    if (isMultiplayer && {time < 5}) exitWith {};
    {
        if (local _x) then {[_x] call hct_h60_hydra_fnc_checkZones};
    } forEach (entities "hct_H60_base");
}, 1] call CBA_fnc_addPerFrameHandler;
