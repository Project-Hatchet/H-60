#pragma hemtt suppress pw3_padded_arg config
#include "script_component.hpp"

class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        units[] = {};
        weapons[] = {};
        requiredVersion = REQUIRED_VERSION;
        // Runtime-only calls into uh60_mfd, uh60_misc and HeliSim (bmkhs_*) need no edge:
        // every function is compiled at preInit. An edge here would load cas after mfd
        // and reorder the Hatchet interaction list (first match wins on overlap).
        // hct_h60_hatchet: we add points to the interaction lists it declares. The edge after
        // it pins the order the systems add theirs in (fms, mfd, anvishud, cas) - the order
        // the game gave them before h60_hatchet existed. The first matching point wins.
        requiredAddons[] = {"hct_UH60", "hct_h60_config", "hct_h60_hatchet", "hct_h60_anvishud"};
        author = "";
        authors[] = {""};
        VERSION_CONFIG;
    };
};

#include "CfgEventHandlers.hpp"

#include "config\cfgVehicles.hpp"
