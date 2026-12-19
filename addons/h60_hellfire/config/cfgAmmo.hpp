class CfgAmmo {
  class M_Scalpel_AT;
  class ACE_Hellfire_AGM114K: M_Scalpel_AT {class ace_missileguidance;};
  class ACE_Hellfire_AGM114N: M_Scalpel_AT {class ace_missileguidance;};
  class HCT_Hellfire_AGM114K: ACE_Hellfire_AGM114K {
    displayName = "$STR_hct_h60_hellfire_AGM114KHellfire";
    model = "z\vtx\addons\h60_hellfire\data\fza_agm114l.p3d";
    proxyShape = "z\vtx\addons\h60_hellfire\data\fza_agm114l.p3d";
    class ace_missileguidance: ace_missileguidance {
      attackProfiles[] = {"hellfire","hellfire_hi","hellfire_lo"};
      canVanillaLock = 0;
      defaultAttackProfile = "hellfire";
      defaultSeekerLockMode = "LOAL";
      defaultSeekerType = "SALH";
      enabled = 0;
      pitchRate = 30; // degrees per second
      yawRate = 30;
      seekerAccuracy = 0.99;
      seekerAngle = 75;
      seekerLockModes[] = {"LOAL","LOBL"};
      defaultNavigationType = "Direct";
      navigationTypes[] = { "Direct", "ZeroEffortMiss" };
      seekerMaxRange = 8000;
      seekerMinRange = 1;
      seekerTypes[] = {"SALH"};
      seekLastTargetPos = 0;
      class navigationStates {
          class initial {
              transitionCondition = "ace_hellfire_fnc_midCourseTransition";
              navigationType = "Direct";
          };
          class terminal {
              transitionCondition = "";
              navigationType = "ZeroEffortMiss";
          };
          // transitions from initial -> termimal
          states[] = {"initial", "terminal"};
      };
    };
    initTime = 0.2;
    thrust = 100;
    thrusttime = 5;
    effectsMissileInit = "RocketBackEffectsRPG";
    soundsetsoniccrack[] = {"hct_sc_wire_flyby_soundset"};
    soundfly[] = {"z\vtx\addons\uh60_weapons\audio\flyby\soundfly1.ogg", 1, 1.5, 400};
    soundsetexplosion[] = {"hct_rocket_explosion_soundset", "hct_soundset_hellfire_explosion", "hct_shell_explosion_reverb_soundset"};
    effectsMissile = "hct_agm114_trail";
    ExplosionEffects = "hct_agm114_explosion";
    submunitionAmmo = "ammo_Penetrator_AGM_02";
  };
  hit = 400;
  class HCT_Hellfire_AGM114N: ACE_Hellfire_AGM114N {
    displayName = "$STR_hct_h60_hellfire_AGM114NHellfire";
    model = "z\vtx\addons\h60_hellfire\data\fza_agm114l.p3d";
    proxyShape = "z\vtx\addons\h60_hellfire\data\fza_agm114l.p3d";
    class ace_missileguidance: ace_missileguidance {
      attackProfiles[] = {"hellfire","hellfire_hi","hellfire_lo"};
      canVanillaLock = 0;
      defaultAttackProfile = "hellfire";
      defaultSeekerLockMode = "LOAL";
      defaultSeekerType = "SALH";
      enabled = 0;
      pitchRate = 30; // degrees per second
      yawRate = 30;
      seekerAccuracy = 0.99;
      seekerAngle = 75;
      seekerLockModes[] = {"LOAL","LOBL"};
      defaultNavigationType = "Direct";
      navigationTypes[] = { "Direct", "ZeroEffortMiss" };
      seekerMaxRange = 8000;
      seekerMinRange = 1;
      seekerTypes[] = {"SALH"};
      seekLastTargetPos = 0;
      class navigationStates {
          class initial {
              transitionCondition = "ace_hellfire_fnc_midCourseTransition";
              navigationType = "Direct";
          };
          class terminal {
              transitionCondition = "";
              navigationType = "ZeroEffortMiss";
          };
          // transitions from initial -> termimal
          states[] = {"initial", "terminal"};
      };
    };
    hit = 400;
    initTime = 0.2;
    thrust = 100;
    thrusttime = 5;
    irLock = 0;
    laserLock = 0;
    manualControl = 0;
  timeToLive = 40;
    effectsMissileInit = "RocketBackEffectsRPG";
    soundsetsoniccrack[] = {"hct_sc_wire_flyby_soundset"};
    soundfly[] = {"z\vtx\addons\uh60_weapons\audio\flyby\soundfly1.ogg", 1, 1.5, 400};
    soundsetexplosion[] = {"hct_rocket_explosion_soundset", "hct_soundset_hellfire_explosion", "hct_shell_explosion_reverb_soundset"};
    effectsMissile = "hct_agm114_trail";
  };
};
