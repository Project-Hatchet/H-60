class CfgMagazines {
  class VehicleMagazine;
  class HCT_M230_Chaingun_L: VehicleMagazine {
    scope = 2;
    ammo = "hct_30mm_shells_hedp";
    descriptionShort = "$STR_hct_h60_cannon_SingleBarrelChainDrivenAutocannonFiring30x113MmM";
    displayname = "$STR_hct_h60_cannon_M230HEDPH60";
    displayNameShort = "$STR_hct_h60_cannon_M230HEDP";
    initspeed = 805;
    pylonWeapon = "hct_chaingun_hedp";
    muzzlePos = "muzzlePos";
    muzzleEnd = "muzzleEnd";
    weight = 164.3;
    count = 300;
    hardpoints[] =    {"HCT_ST_L"};
    model = QPATHTOF(data\M230_L.p3d);
    class mfdElements {
      class HCT_H60 {
        #include "gunMFD.hpp"
      };
    };
  };
  class HCT_M230_Chaingun_R: HCT_M230_Chaingun_L {
    hardpoints[] =    {"HCT_ST_R"};
    model = QPATHTOF(data\M230_R.p3d);
  };
};
