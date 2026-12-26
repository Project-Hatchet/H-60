#define HMD_COLOR color[]={QUOTE(USERNNN(USERMFDV_HMD_R)), QUOTE(USERNNN(USERMFDV_HMD_G)), QUOTE(USERNNN(USERMFDV_HMD_B)), QUOTE(USERNNN(USERMFDV_HMD_A))}

// The helmet display, the HUD-24T's layout, for every variant. Class Draw of each is the
// same file; the two classes differ only in the seat that mounts them.
class NVGHUD {
    #include "NVGHUD\defines.hpp"
    #include "NVGHUD\MFD.hpp"
    HMD_COLOR;
};
class NVGHUD_COPILOT {
    #include "NVGHUD\defines.hpp"
    #include "NVGHUD\MFD.hpp"
    HMD_COLOR;
};

// The MH-60M's: the same display plus its extras - the waypoint, FLIR and weapon cues
// (NVGHUD\bones\cues.hpp, NVGHUD\draw\cues.hpp)
#define HUD_MH_CUES
class NVGHUD_MH {
    #include "NVGHUD\defines.hpp"
    #include "NVGHUD\MFD.hpp"
    HMD_COLOR;
};
class NVGHUD_MH_COPILOT {
    #include "NVGHUD\defines.hpp"
    #include "NVGHUD\MFD.hpp"
    HMD_COLOR;
};
#undef HUD_MH_CUES

// The MH-60M's old display, under its old names for configs outside the pack that mount it
class ANVISHUD: NVGHUD_MH {};
class ANVISHUD_COPILOT: NVGHUD_MH_COPILOT {};

class CfgVehicles {
    class Helicopter_Base_F;
    class Helicopter_Base_H: Helicopter_Base_F {
        class hct_driver;
        class hct_copilot;
    }; // Helicopter_Base_H
    class Heli_Transport_01_base_F: Helicopter_Base_H {
        class hct_driver: hct_driver {
            class interaction;
            class modules;
        }; // hct_driver
        class hct_copilot: hct_copilot {
            class interaction;
            class modules;
        }; // hct_copilot
        class MFD;
    }; // Heli_Transport_01_base_F
    class hct_H60_base: Heli_Transport_01_base_F {
        mfdMaxUserValues = 109;   //0-99, then HeliSim's 100-108 (main/script_macros.hpp)
        class hct_driver: hct_driver {
            class modules: modules {
                class anvishud {
                    startOnEnter = 1;
                }; // anvishud
            }; // modules
        }; // hct_driver
        class hct_copilot: hct_copilot {
            class modules: modules {
                class anvishud {
                    startOnEnter = 1;
                }; // anvishud
            }; // modules
        }; // hct_driver
    }; // hct_H60_base
}; // CfgVehicles
