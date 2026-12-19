class CfgWeapons {
    class autocannon_Base_F;
    class autocannon_30mm_RCWS: autocannon_Base_F {
      class player;
      class manual;
    };
    class hct_chaingun_hedp: autocannon_30mm_RCWS {
      displayName = "$STR_hct_h60_cannon_M230Chaingun";
      displayNameShort = "$STR_hct_h60_cannon_M230HEDP";
      magazines[] = {"HCT_M230_Chaingun_L", "HCT_M230_Chaingun_R"};
      class player: player {
        displayName = "$STR_hct_h60_cannon_M230HEDP";
        reloadTime = 0.109;
			  dispersion = 0.006;
      class StandardSound 
      {
          soundSetShot[] = {"hct_soundset_cannon_shot"};
      };	
      };
      class gunParticles
      {
          class effect1
          {
              positionName = "cartridge_pos";
              directionName = "cartridge_dir";
              effectName = "MachineGunCartridge1";
          };
          class effect2
          {
              positionName = "muzzle_effect_pos";
              directionName = "muzzleend";
              effectName = "MachineGun1";
          };
      };
      class EventHandlers {
        class hct_chaingun {
          fired = "_this call hct_h60_cannon_fnc_firedChaingun";
        };
      };
    };
};
