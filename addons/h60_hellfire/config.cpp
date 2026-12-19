#pragma hemtt suppress pw3_padded_arg config
#include "script_component.hpp"

// The AGM-114 Hellfire: its ammunition, pylon magazines, launchers, launch effects, guidance
// start-up and model. Same shape as the AH-64D's fza_ah64_hellfire. h60_weapons stays the
// shared layer (laser codes, the lock check, the fire command, the weapons page macros).
class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        units[] = {};
        weapons[] = {};
        requiredVersion = REQUIRED_VERSION;
        // hct_h60_weapons: brings the ACE Hellfire classes this addon inherits from.
        // The aircraft name the magazines as text, so they need no edge to this addon.
        requiredAddons[] = {"hct_h60_weapons"};
        author = "";
        authors[] = {""};
        VERSION_CONFIG;
    };
};

#include "CfgEventHandlers.hpp"

// The drawing macros the pylon picture (config\hellfireMFD.hpp) is written with.
#include "\z\vtx\addons\uh60_weapons\config\mfdDefines.hpp"
#include "config\cfgEffects.hpp"
#include "config\cfgCloudlets.hpp"
#include "config\cfgAmmo.hpp"
#include "config\cfgWeapons.hpp"
#include "config\cfgMagazines.hpp"
#include "config\cfgSoundSets.hpp"
#include "config\cfgSoundShaders.hpp"
