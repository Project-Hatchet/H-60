// Two stations of three slots each, one per rocket zone: 1/2 = zone A left/right, 3/4 = zone B,
// 5/6 = zone E. Guns and missiles use slots 1 and 2. Rockets load by zone only: no
// aircraft takes the full 19-round pods (HCT_ST_POD). Slot N draws at the model's pylon proxy .00N.
class TransportPylonsComponent {
    uiPicture = "z\vtx\addons\MH60M\Data\UI\vtx_mh60m_dap_3den_ca.paa";
    class Pylons {
        class pylons1 {
            attachment = "HCT_M230_Chaingun_L";
            priority = 5;
            hardpoints[] = {
              "HCT_ST_L", "HCT_ST_ZONE_A"
            };
            UIposition[] = {0.59, 0.41};
        };
        class pylons2: pylons1 {
            attachment = "HCT_PylonRack_M261_M151_zoneA";
            mirroredMissilePos = 1;
            hardpoints[] = {
              "HCT_ST_R", "HCT_ST_ZONE_A"
            };
            UIposition[] = {0.08, 0.41};
        };
        class pylons3: pylons1 { // zone B, left
            attachment = "";
            priority = 4;
            hardpoints[] = {"HCT_ST_ZONE_B"};
            UIposition[] = {0.59, 0.46};
        };
        class pylons4: pylons3 { // zone B, right
            attachment = "HCT_PylonRack_M261_M151_zoneB";
            mirroredMissilePos = 3;
            UIposition[] = {0.08, 0.46};
        };
        class pylons5: pylons1 { // zone E, left
            attachment = "";
            priority = 3;
            hardpoints[] = {"HCT_ST_ZONE_E"};
            UIposition[] = {0.59, 0.51};
        };
        class pylons6: pylons5 { // zone E, right
            attachment = "HCT_PylonRack_M261_M151_zoneE";
            mirroredMissilePos = 5;
            UIposition[] = {0.08, 0.51};
        };
    };
    class Presets { // one entry per slot, or the game logs an error
        class Empty {
            displayName = "$STR_hct_mh60m_Empty";
            attachment[] = {};
        };
        // M230 on the left, rocket zones A, B and E or Hellfires on the right
        class Default {
            displayName = "$STR_hct_mh60m_Default";
            attachment[] = {"HCT_M230_Chaingun_L", "HCT_PylonRack_M261_M151_zoneA", "", "HCT_PylonRack_M261_M151_zoneB", "", "HCT_PylonRack_M261_M151_zoneE"};
        };
        class EscortA {
            displayName = "$STR_hct_mh60m_EscortA";
            attachment[] = {"HCT_M230_Chaingun_L", "HCT_PylonRack_M261_M151_zoneA", "", "HCT_PylonRack_M261_M255A1_zoneB", "", "HCT_PylonRack_M261_M278_zoneE"};
        };
        class EscortB {
            displayName = "$STR_hct_mh60m_EscortB";
            attachment[] = {"HCT_M230_Chaingun_L", "HCT_PylonRack_M261_M255A1_zoneA", "", "HCT_PylonRack_M261_M151_zoneB", "", "HCT_PylonRack_M261_M151_zoneE"};
        };
        class AntiTank {
            displayName = "$STR_hct_mh60m_AntiTank";
            attachment[] = {"HCT_M230_Chaingun_L", "HCT_4Rnd_ACE_Hellfire_AGM114K", "", "", "", ""};
        };
    };
}; // TransportPylonsComponent
