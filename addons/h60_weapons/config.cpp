#pragma hemtt suppress pw3_padded_arg config
#include "script_component.hpp"

class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        units[] = {"hct_pylon"};
        weapons[] = {};
        requiredVersion = REQUIRED_VERSION;
        requiredAddons[] = {
          "hct_UH60",
          "hct_h60_config",
          "ace_hellfire",
          "ace_missileguidance",
          "hct_h60_mfd",
          "hct_h60_anvishud", // pins our Hatchet module after the HUD's, the order before h60_hatchet existed
          "ace_laser",
          "ace_pylons"
        };
        author = "";
        authors[] = {""};
        VERSION_CONFIG;
    };
};

#include "CfgEventHandlers.hpp"

#include "config\mfdDefines.hpp"
// Sound base classes the weapon addons (cannon, Hellfire, rockets) build their sound sets on.
#include "config\sounds\cfgDistanceFilters.hpp"
#include "config\sounds\cfgSound3DProcessors.hpp"
#include "config\sounds\cfgSoundCurves.hpp"
#include "config\sounds\cfgSoundShaders.hpp"
#include "config\sounds\cfgSoundSets.hpp"
#include "config\cfgEffects.hpp"
#include "config\cfgCloudlets.hpp"
#include "config\cfgAmmo.hpp"
#include "config\cfgWeapons.hpp"
#include "config\cfgMagazines.hpp"
#include "config\pylonPositionSlider.hpp"
#include "config\cfgVehicles.hpp"
#include "config\armaKeybinds.hpp"
