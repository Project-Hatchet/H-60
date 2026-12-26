class CfgWeapons {
    class ace_hellfire_launcher;
    class ace_hellfire_launcher_L;
    class ace_hellfire_launcher_N;
    class hct_hellfire_launcher: ace_hellfire_launcher {
      ace_laser_showHud = 0;
      class StandardSound {
        soundSetShot[] = {"hct_soundset_hellfire_shot"};
      };
      magazines[] = {"HCT_4Rnd_ACE_Hellfire_AGM114K"};
      class EventHandlers {
        class hct_hellfire {
          fired = "_this call hct_h60_hellfire_fnc_fired";
        };
      };
    };
    class hct_hellfire_launcher_N: ace_hellfire_launcher_N {
      ace_laser_showHud = 0;
      class StandardSound {
        soundSetShot[] = {"hct_soundset_hellfire_shot"};
      };
      magazines[] = {"HCT_4Rnd_ACE_Hellfire_AGM114N"};
      class EventHandlers {
        class hct_hellfire {
          fired = "_this call hct_h60_hellfire_fnc_fired";
        };
      };
    };
};
