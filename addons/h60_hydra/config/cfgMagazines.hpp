#include "rocketMFD.hpp"

class CfgMagazines {
  class PylonRack_12Rnd_missiles;
	class HCT_PylonRack_M261_M229: PylonRack_12Rnd_missiles {
    hardpoints[] = {"HCT_ST_L","HCT_ST_R","HCT_ST_OUTBOARD"};
		author = "Ampersand";
		count = 19;
    displayName = "$STR_hct_h60_hydra_N19xHydra70M229H60";
    displayNameShort = "$STR_hct_h60_hydra_Hydra70M229";
    descriptionShort = "$STR_hct_h60_hydra_TooltipM229";
    ammo = "HCT_Hydra_M229";
    mass = 300.4; // 36.3 kg launcher, 6.2 per motor, 7.7 per warhead
    model = QPATHTOF(data\fza_pod_m261.p3d);
    pylonWeapon = "hct_hydra";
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
    displayName = QUOTE($STR_hct_h60_hydra_N19xHydra70##NAME##H60); \
    displayNameShort = QUOTE($STR_hct_h60_hydra_Hydra70##NAME); \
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
    hardpoints[] = {"HCT_ST_L","HCT_ST_R","HCT_ST_OUTBOARD"};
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
};
