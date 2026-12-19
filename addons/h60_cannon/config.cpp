#pragma hemtt suppress pw3_padded_arg config
#include "script_component.hpp"

// The M230 30 mm chain gun: its ammunition, pylon magazines, weapon, sounds and model.
// Same shape as the AH-64D's fza_ah64_cannon. h60_weapons stays the shared layer (master
// arm, weapon select and fire, laser, jettison, the weapons page macros); each weapon
// has its own addon on top of it.
class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        units[] = {};
        weapons[] = {};
        requiredVersion = REQUIRED_VERSION;
        // hct_h60_weapons: brings the game and ACE weapon classes this addon inherits from.
        // The aircraft name the magazines as text, so they need no edge to this addon.
        requiredAddons[] = {"hct_h60_weapons"};
        author = "";
        authors[] = {""};
        VERSION_CONFIG;
    };
};

#include "CfgEventHandlers.hpp"

// The drawing macros the pylon picture (config\gunMFD.hpp) is written with.
#include "\z\vtx\addons\uh60_weapons\config\mfdDefines.hpp"
#include "config\cfgAmmo.hpp"
#include "config\cfgWeapons.hpp"
#include "config\cfgMagazines.hpp"
#include "config\cfgSoundSets.hpp"
#include "config\cfgSoundShaders.hpp"
