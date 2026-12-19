class CfgMagazines {
  class PylonRack_12Rnd_missiles;
	class HCT_PylonRack_M261_M229: PylonRack_12Rnd_missiles {
    hardpoints[] = {"HCT_ST_L","HCT_ST_R","HCT_ST_OUTBOARD"};
		author = "Ampersand";
		count = 19;
    displayName = "$STR_hct_h60_hydra_N19xHydra70M229H60";
    displayNameShort = "$STR_hct_h60_hydra_Hydra70M229";
    mass = 300.4; // 36.3 kg launcher, 6.2 per motor, 7.7 per warhead
    model = QPATHTOF(data\fza_pod_m261.p3d);
    pylonWeapon = "hct_hydra";
    class mfdElements {
      class HCT_H60 {
        #include "rocketMFD.hpp"
      };
    };
	};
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
        #include "rocketMFD.hpp"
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
    mass = 336.5; // 36.3 kg launcher, 15.8 per rocket
    model = QPATHTOF(data\fza_pod_m261.p3d);
    pylonWeapon = "hct_apkws";
    class mfdElements {
      class HCT_H60 {
        #include "rocketMFD.hpp"
      };
    };
  };
};
