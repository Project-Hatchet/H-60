#pragma hemtt suppress pw3_padded_arg config
#include "script_component.hpp"

// The 70 mm rockets: Hydra 70, APKWS and the hidden DAGR, their M261 pod magazines, launchers,
// the pod and rocket models, and the flechette rocket's scripts. Same shape as the AH-64D's fza_ah64_hydra. h60_weapons stays the shared
// layer (laser codes, the fire commands and keybinds, the weapons page macros).
class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        units[] = {};
        weapons[] = {};
        requiredVersion = REQUIRED_VERSION;
        // hct_h60_weapons: brings the game and ACE rocket classes this addon inherits from.
        // The aircraft name the magazines as text, so they need no edge to this addon.
        requiredAddons[] = {"hct_h60_weapons"};
        author = "";
        authors[] = {""};
        VERSION_CONFIG;
    };
};

#include "CfgEventHandlers.hpp"
#include "Cfg3DEN.hpp"

// The drawing macros the pylon picture (config\rocketMFD.hpp) is written with.
#include "\z\vtx\addons\uh60_weapons\config\mfdDefines.hpp"
#include "config\cfgEffects.hpp"
#include "config\cfgCloudlets.hpp"
#include "config\cfgAmmo.hpp"
#include "config\cfgWeapons.hpp"
#include "config\cfgMagazines.hpp"
#include "config\cfgSoundSets.hpp"
#include "config\cfgSoundShaders.hpp"
