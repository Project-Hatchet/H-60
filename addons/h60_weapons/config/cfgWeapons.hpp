class CfgWeapons {
    class ace_hellfire_launcher;
    class ace_hellfire_launcher_L;
    class ace_hellfire_launcher_N;
    class hct_hellfire_launcher: ace_hellfire_launcher {
      ace_laser_showHud = 0;
      magazines[] = {"HCT_4Rnd_ACE_Hellfire_AGM114K"};
      class EventHandlers {
        class hct_hellfire {
          fired = "_this call hct_h60_weapons_fnc_fired";
        };
      };
    };
    class hct_hellfire_launcher_N: ace_hellfire_launcher_N {
      ace_laser_showHud = 0;
      magazines[] = {"HCT_4Rnd_ACE_Hellfire_AGM114N"};
      class EventHandlers {
        class hct_hellfire {
          fired = "_this call hct_h60_weapons_fnc_fired";
        };
      };
    };
  class RocketPods;
  class missiles_DAR: RocketPods {
    class Burst;
    class Far_AI;
    class Medium_AI;
  };
  class hct_hydra: missiles_DAR{
    displayName = "$STR_hct_h60_weapons_M299";
    displayNameShort = "$STR_hct_h60_weapons_M299";
    magazines[] = {"HCT_PylonRack_M261_M229"};
    class Burst: Burst {
      displayName = "$STR_hct_h60_weapons_M299Ripple";
    };
    class Single: Burst {
      displayName = "$STR_hct_h60_weapons_M299Single";
      autoFire = 0;
    };
    modes[] = {"Far_AI","Medium_AI", "Single", "Burst"};
  };

  class ace_missileguidance_dagr;
  class hct_dagr: ace_missileguidance_dagr {
    magazines[] = {"HCT_PylonRack_M261_DAGR"};
    class Burst;
    class Far_AI;
    class Medium_AI;
  };
	class hct_apkws: hct_dagr {
    displayName = "$STR_hct_h60_weapons_APKWS";
    displayNameShort = "$STR_hct_h60_weapons_APKWS";
    magazines[] = {"HCT_PylonRack_M261_APKWS"};
    class Burst: Burst {
      displayName = "$STR_hct_h60_weapons_APKWS";
    };
    class Far_AI: Far_AI {displayName = "$STR_hct_h60_weapons_APKWS";};
    class Medium_AI: Medium_AI {displayName = "$STR_hct_h60_weapons_APKWS";};
  };
};
