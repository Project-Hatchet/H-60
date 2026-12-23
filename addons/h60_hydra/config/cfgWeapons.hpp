class CfgWeapons {
  class RocketPods;
  class missiles_DAR: RocketPods {
    class Burst;
    class Far_AI;
    class Medium_AI;
  };
  class hct_hydra: missiles_DAR{
    displayName = "$STR_hct_h60_hydra_M261";
    displayNameShort = "$STR_hct_h60_hydra_M261";
    magazines[] = {"HCT_PylonRack_M261_M151", "HCT_PylonRack_M261_M229", "HCT_PylonRack_M261_M282", "HCT_PylonRack_M261_M278", "HCT_PylonRack_M261_M255A1", "HCT_PylonRack_M261_M264"};
    // Sets the burst distance of a payload rocket (the M255A1 and M264); the others pass straight through
    class EventHandlers {
      class hct_hydra {
        fired = "_this call hct_h60_hydra_fnc_payloadFired";
      };
    };
    // The two AI modes are the game's: named and given the firing sound here so they match ours.
    class Far_AI: Far_AI {
      displayName = "$STR_hct_h60_hydra_M261";
      class StandardSound {soundSetShot[] = {"hct_soundset_hydra_shot"};};
    };
    class Medium_AI: Medium_AI {
      displayName = "$STR_hct_h60_hydra_M261";
      class StandardSound {soundSetShot[] = {"hct_soundset_hydra_shot"};};
    };
    class Burst: Burst {
      displayName = "$STR_hct_h60_hydra_M261Ripple";
      class StandardSound {soundSetShot[] = {"hct_soundset_hydra_shot"};};
    };
    class Single: Burst {
      displayName = "$STR_hct_h60_hydra_M261Single";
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
    displayName = "$STR_hct_h60_hydra_APKWS";
    displayNameShort = "$STR_hct_h60_hydra_APKWS";
    magazines[] = {"HCT_PylonRack_M261_APKWS"};
    class Burst: Burst {
      displayName = "$STR_hct_h60_hydra_APKWS";
      class StandardSound {soundSetShot[] = {"hct_soundset_hydra_shot"};};
    };
    class Far_AI: Far_AI {
      displayName = "$STR_hct_h60_hydra_APKWS";
      class StandardSound {soundSetShot[] = {"hct_soundset_hydra_shot"};};
    };
    class Medium_AI: Medium_AI {
      displayName = "$STR_hct_h60_hydra_APKWS";
      class StandardSound {soundSetShot[] = {"hct_soundset_hydra_shot"};};
    };
  };
};
