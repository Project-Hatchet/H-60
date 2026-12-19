class CfgWeapons {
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
