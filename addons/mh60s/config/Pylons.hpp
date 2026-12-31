// The DAP's layout (MH60M Pylons.hpp): two stations of three slots each, one per rocket zone.
// 1/2 = zone A left/right (or a gun or missiles), 3/4 = zone B, 5/6 = zone E.
// APKWS is the only rocket it takes, so its slots use that type's own hardpoints.
class TransportPylonsComponent {
    uiPicture = "z\vtx\addons\MH60M\Data\UI\vtx_mh60m_dap_3den_ca.paa";
    class Pylons {
        class pylons1 {
            attachment = "HCT_4Rnd_ACE_Hellfire_AGM114K";
            priority = 5;
            hardpoints[] = {
              "HCT_ST_L", "HCT_ST_APKWS_A"
            };
            UIposition[] = {0.59, 0.41};
        };
        class pylons2: pylons1 {
            attachment = "HCT_PylonRack_M261_APKWS_zoneA";
            mirroredMissilePos = 1;
            hardpoints[] = {
              "HCT_ST_R", "HCT_ST_APKWS_A"
            };
            UIposition[] = {0.08, 0.41};
        };
        class pylons3: pylons1 { // zone B, left
            attachment = "";
            priority = 4;
            hardpoints[] = {"HCT_ST_APKWS_B"};
            UIposition[] = {0.59, 0.46};
        };
        class pylons4: pylons3 { // zone B, right
            attachment = "HCT_PylonRack_M261_APKWS_zoneB";
            mirroredMissilePos = 3;
            UIposition[] = {0.08, 0.46};
        };
        class pylons5: pylons1 { // zone E, left
            attachment = "";
            priority = 3;
            hardpoints[] = {"HCT_ST_APKWS_E"};
            UIposition[] = {0.59, 0.51};
        };
        class pylons6: pylons5 { // zone E, right
            attachment = "HCT_PylonRack_M261_APKWS_zoneE";
            mirroredMissilePos = 5;
            UIposition[] = {0.08, 0.51};
        };
    };
    class Presets { // one entry per slot, or the game logs an error
        class Empty {
            displayName = "$STR_hct_mh60s_Empty";
            attachment[] = {};
        };
        class Default {
            displayName = "$STR_hct_mh60s_Default";
            attachment[] = {"HCT_PylonRack_M261_APKWS_zoneA", "HCT_4Rnd_ACE_Hellfire_AGM114K", "HCT_PylonRack_M261_APKWS_zoneB", "", "HCT_PylonRack_M261_APKWS_zoneE", ""};
        };
        class Interdiction {
            displayName = "$STR_hct_mh60s_N20mmDAGR";
            attachment[] = {"PylonWeapon_300Rnd_20mm_shells", "HCT_PylonRack_M261_APKWS_zoneA", "", "HCT_PylonRack_M261_APKWS_zoneB", "", "HCT_PylonRack_M261_APKWS_zoneE"};
        };
        class APKWS {
            displayName = "$STR_hct_mh60s_APKWS";
            attachment[] = {"HCT_PylonRack_M261_APKWS_zoneA", "HCT_PylonRack_M261_APKWS_zoneA", "HCT_PylonRack_M261_APKWS_zoneB", "HCT_PylonRack_M261_APKWS_zoneB", "HCT_PylonRack_M261_APKWS_zoneE", "HCT_PylonRack_M261_APKWS_zoneE"};
        };
        class Hellfire {
            displayName = "$STR_hct_mh60s_Hellfire";
            attachment[] = {"HCT_4Rnd_ACE_Hellfire_AGM114K", "HCT_4Rnd_ACE_Hellfire_AGM114K", "", "", "", ""};
        };
    };
}; // TransportPylonsComponent
