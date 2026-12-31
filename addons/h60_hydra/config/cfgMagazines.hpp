#include "rocketMFD.hpp"

class CfgMagazines {
  class PylonRack_12Rnd_missiles;
	class HCT_PylonRack_M261_M229: PylonRack_12Rnd_missiles {
    hardpoints[] = {"HCT_ST_POD"}; // on no aircraft, they load by zone; kept for scripts that force it on
		author = "Ampersand";
		count = 19;
    displayName = "$STR_hct_h60_hydra_N19xHydra70M229H60";
    displayNameShort = "$STR_hct_h60_hydra_M229";
    descriptionShort = "$STR_hct_h60_hydra_TooltipM229";
    ammo = "HCT_Hydra_M229";
    mass = 300.4; // 36.3 kg launcher, 6.2 per motor, 7.7 per warhead
    model = QPATHTOF(data\fza_pod_m261.p3d);
    pylonWeapon = "hct_hydra_M229";
    class mfdElements {
      class HCT_H60 {
        class Bones {};
        ROCKET_PICTURE("6RC")
      };
    };
	};
  // The other warheads on the same 19-tube pod. CODE is the type code on the pylon picture.
  #define ROCKET_POD(NAME,CODE,MASS) \
  class HCT_PylonRack_M261_##NAME: HCT_PylonRack_M261_M229 { \
    ammo = QUOTE(HCT_Hydra_##NAME); \
    pylonWeapon = QUOTE(hct_hydra_##NAME); \
    displayName = QUOTE($STR_hct_h60_hydra_N19xHydra70##NAME##H60); \
    displayNameShort = QUOTE($STR_hct_h60_hydra_##NAME); \
    descriptionShort = QUOTE($STR_hct_h60_hydra_Tooltip##NAME); \
    mass = MASS; \
    class mfdElements { \
      class HCT_H60 { \
        class Bones {}; \
        ROCKET_PICTURE(CODE) \
      }; \
    }; \
  }
  ROCKET_POD(M151,"6PD",233.9); // 36.3 kg launcher, 6.2 per motor, 4.2 per warhead
  ROCKET_POD(M282,"6MP",273.8); // 6.3 per warhead
  ROCKET_POD(M278,"6IR",247.2); // 4.9 per warhead
  ROCKET_POD(M255A1,"6FL",275.7); // 6.4 per warhead
  ROCKET_POD(M264,"6SK",228.2); // 3.9 per warhead
  class PylonRack_12Rnd_PG_missiles;
  class HCT_PylonRack_M261_DAGR: PylonRack_12Rnd_PG_missiles {
    scope = 1;
    //hardpoints[] = {"HCT_ST_L","HCT_ST_R","HCT_ST_OUTBOARD"};
    hardpoints[] = {};
    ammo = "ACE_Hydra70_DAGR";
    author = "Ampersand";
    count = 19;
    displayName = "$STR_hct_h60_hydra_N19xDAGRH60";
    displayNameShort = "$STR_hct_h60_hydra_DAGR";
    mass = 336.5; // 36.3 kg launcher, 15.8 per rocket
    model = QPATHTOF(data\fza_pod_m261.p3d);
    pylonWeapon = "hct_dagr";
    class mfdElements {
      class HCT_H60 {
        class Bones {};
        ROCKET_PICTURE("6PD")
      };
    };
  };
  class HCT_PylonRack_M261_APKWS: PylonRack_12Rnd_PG_missiles {
    hardpoints[] = {"HCT_ST_POD"};
    ammo = "HCT_APKWS";
    author = "Ampersand";
    count = 19;
    displayName = "$STR_hct_h60_hydra_N19xAPKWSH60";
    displayNameShort = "$STR_hct_h60_hydra_APKWS";
    descriptionShort = "$STR_hct_h60_hydra_TooltipAPKWS";
    mass = 336.5; // 36.3 kg launcher, 15.8 per rocket
    model = QPATHTOF(data\fza_pod_m261.p3d);
    pylonWeapon = "hct_apkws";
    class mfdElements {
      class HCT_H60 {
        class Bones {};
        ROCKET_PICTURE("6PD")
      };
    };
  };

  // The same pod loaded by zone, as on the AH-64D: A 12 tubes, B 4, E 3. Each zone is its own
  // pylon slot, so one pod can carry up to three rocket types. Zone A carries the pod itself
  // (hct_zonePod): fnc_checkZones clears zones B and E when it is not fitted.
  // Zone A is the M261 body with its 12 outer tubes; B (4) and E (3) are only their rockets,
  // drawn into it from the same point. Tube layout and order are the AH-64D's.
  #define ZONE_A_MODEL QPATHTOF(data\pod_m261_zoneA.p3d)
  #define ZONE_B_MODEL QPATHTOF(data\pod_m261_zoneB.p3d)
  #define ZONE_E_MODEL QPATHTOF(data\pod_m261_zoneE.p3d)
  // Each type also has hardpoints of its own (HCT_ST_APKWS_A), for an aircraft that takes only that.
  // ROUND is the mass of one rocket (kg); 36.3 kg is the launcher.
  #define ROCKET_ZONES(NAME,CODE,ROUND) \
  class HCT_PylonRack_M261_##NAME##_zoneA: HCT_PylonRack_M261_##NAME { \
    hardpoints[] = {"HCT_ST_ZONE_A", QUOTE(HCT_ST_##NAME##_A)}; \
    hct_zonePod = 1; \
    count = 12; \
    displayName = QUOTE($STR_hct_h60_hydra_ZoneA##NAME); \
    mass = 36.3 + 12 * ROUND; \
    model = ZONE_A_MODEL; \
    class mfdElements { \
      class HCT_H60 { \
        class Bones {}; \
        ROCKET_ZONE_A_PICTURE(CODE) \
      }; \
    }; \
  }; \
  class HCT_PylonRack_M261_##NAME##_zoneB: HCT_PylonRack_M261_##NAME { \
    hardpoints[] = {"HCT_ST_ZONE_B", QUOTE(HCT_ST_##NAME##_B)}; \
    count = 4; \
    displayName = QUOTE($STR_hct_h60_hydra_ZoneB##NAME); \
    mass = 4 * ROUND; \
    model = ZONE_B_MODEL; \
    class mfdElements { \
      class HCT_H60 { \
        class Bones {}; \
        ROCKET_ZONE_PICTURE(CODE,-0.035) \
      }; \
    }; \
  }; \
  class HCT_PylonRack_M261_##NAME##_zoneE: HCT_PylonRack_M261_##NAME { \
    hardpoints[] = {"HCT_ST_ZONE_E", QUOTE(HCT_ST_##NAME##_E)}; \
    count = 3; \
    displayName = QUOTE($STR_hct_h60_hydra_ZoneE##NAME); \
    mass = 3 * ROUND; \
    model = ZONE_E_MODEL; \
    class mfdElements { \
      class HCT_H60 { \
        class Bones {}; \
        ROCKET_ZONE_PICTURE(CODE,0.015) \
      }; \
    }; \
  }
  ROCKET_ZONES(M151,"6PD",10.4);
  ROCKET_ZONES(M229,"6RC",13.9);
  ROCKET_ZONES(M282,"6MP",12.5);
  ROCKET_ZONES(M278,"6IR",11.1);
  ROCKET_ZONES(M255A1,"6FL",12.6);
  ROCKET_ZONES(M264,"6SK",10.1);
  ROCKET_ZONES(APKWS,"6PD",15.8);
};
