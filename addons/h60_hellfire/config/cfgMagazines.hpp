class CfgMagazines {
  class PylonRack_4Rnd_ACE_Hellfire_AGM114K;
  class PylonRack_4Rnd_ACE_Hellfire_AGM114N;
  class HCT_4Rnd_ACE_Hellfire_AGM114K: PylonRack_4Rnd_ACE_Hellfire_AGM114K { // 4x Launcher Support Rack
    hardpoints[] = {"HCT_ST_L","HCT_ST_R","HCT_ST_OUTBOARD"};
    displayName = "$STR_hct_h60_hellfire_N4xAGM114KH60";
    //count = 4;
    weight = 251.92;
    //hardpoints[] = {"UNI_SCALPEL", "CUP_NATO_HELO_LARGE", "RHS_HP_HELLFIRE_RACK", "RHS_HP_LONGBOW_RACK"};
    ammo = "HCT_Hellfire_AGM114K";
    pylonWeapon = "hct_hellfire_launcher";
    class mfdElements {
      class HCT_H60 {
        #include "hellfireMFD.hpp"
      };
    };
  };
  class HCT_4Rnd_ACE_Hellfire_AGM114N: PylonRack_4Rnd_ACE_Hellfire_AGM114N { // 4x Launcher Support Rack
    hardpoints[] = {"HCT_ST_L","HCT_ST_R","HCT_ST_OUTBOARD"};
    displayName = "$STR_hct_h60_hellfire_N4xAGM114NH60";
    //count = 4;
    weight = 251.92;
    mass = 257; // 65 for launcher, 48 per missile
    //hardpoints[] = {"UNI_SCALPEL", "CUP_NATO_HELO_LARGE", "RHS_HP_HELLFIRE_RACK", "RHS_HP_LONGBOW_RACK"};
    ammo = "HCT_Hellfire_AGM114N";
    pylonWeapon = "hct_hellfire_launcher_N";
    class mfdElements {
      class HCT_H60 {
        #include "hellfireMFD.hpp"
      };
    };
  };
};
