#pragma hemtt suppress pw3_padded_arg config
#include "script_component.hpp"

// The Hatchet cockpit: every interaction point the base aircraft has, whole - where it
// is, how it moves, its label and sound, and what it does. Same shape as the AH-64D's
// fza_ah64_hatchet. h60_config declares the seats (hct_driver, hct_copilot, hct_cargo)
// and their modules; this addon fills in their interaction lists, so the base names no
// system function. The functions called here belong to the systems (h60_helisim,
// h60_misc, h60_weapons, h60_ground): they are run-time calls and need no load edge.
//
// Load order matters: the first matching interaction point wins, and the list is in
// load order. Every addon that adds points to these lists (h60_mfd, h60_cas, h60_fms,
// h60_anvishud, h60_misc, h60_acre) requires this one, so the cockpit's own points
// come first, as they did when they lived in h60_config.
class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        units[] = {};
        weapons[] = {};
        requiredVersion = REQUIRED_VERSION;
        requiredAddons[] = {"hct_UH60", "hct_h60_config"};
        author = "";
        authors[] = {""};
        VERSION_CONFIG;
    };
};

#include "components\cfgHatchet.hpp"

class CfgVehicles {
    class Heli_Transport_01_base_F;
    class hct_H60_base: Heli_Transport_01_base_F {
        // Both pilot seats get the same cockpit.
        class hct_driver {
            class interaction {
                crossHair=0;
                #include "components\cockpit\CfgHelp.hpp"
                #include "components\cockpit\CfgStartUp.hpp"
                #include "components\cockpit\CfgMisc.hpp"
                #include "components\cockpit\CfgStores.hpp"
            };
        };
        class hct_copilot {
            class interaction {
                crossHair=0;
                #include "components\cockpit\CfgHelp.hpp"
                #include "components\cockpit\CfgStartUp.hpp"
                #include "components\cockpit\CfgMisc.hpp"
                #include "components\cockpit\CfgStores.hpp"
            };
        };
        class hct_cargo {
            class interaction {
                #include "components\cabin\CfgDoors.hpp"
            };
        };
    };
};
