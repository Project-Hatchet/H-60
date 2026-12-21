class CfgAmmo {
  class M_Scalpel_AT;
  class ACE_Hellfire_AGM114K: M_Scalpel_AT {class ace_missileguidance;};
  class ACE_Hellfire_AGM114N: M_Scalpel_AT {class ace_missileguidance;};
  class HCT_Hellfire_AGM114K: ACE_Hellfire_AGM114K {
    displayName = "$STR_hct_h60_weapons_AGM114KHellfire";
    model = "z\vtx\addons\uh60_weapons\fza_agm114l.p3d";
    proxyShape = "z\vtx\addons\uh60_weapons\fza_agm114l.p3d";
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
    effectsMissile = "hct_agm114_trail";
    ExplosionEffects = "hct_agm114_explosion";
    submunitionAmmo = "ammo_Penetrator_AGM_02";
  };
  hit = 400;
  class HCT_Hellfire_AGM114N: ACE_Hellfire_AGM114N {
    displayName = "$STR_hct_h60_weapons_AGM114NHellfire";
    model = "z\vtx\addons\uh60_weapons\fza_agm114l.p3d";
    proxyShape = "z\vtx\addons\uh60_weapons\fza_agm114l.p3d";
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
    effectsMissile = "hct_agm114_trail";
  };

  class M_PG_AT;
  class HCT_APKWS: M_PG_AT
  {
  	displayName = "$STR_hct_h60_weapons_AGR20APKWS";
  	displayNameShort = "$STR_hct_h60_weapons_APKWS";
  	description = "$STR_hct_h60_weapons_AGR20AdvancedPrecisionKillWeaponSystemLaserGuide";
  	descriptionShort = "$STR_hct_h60_weapons_AGR20APKWSGuidedRocket";
  	irLock = 0;
  	laserLock = 0;
  	manualControl = 0;
  	maxSpeed = 300;
  	ace_rearm_caliber = 70;
  	class ace_missileguidance
  	{
  		enabled = 1;
  		minDeflection = 0.0005;
  		maxDeflection = 0.0025;
  		incDeflection = 0.0005;
  		canVanillaLock = 0;
  		defaultSeekerType = "SALH";
  		seekerTypes[] = {"SALH"};
  		defaultSeekerLockMode = "LOAL";
  		seekerLockModes[] = {"LOAL"};
  		seekerAngle = 40; //
  		seekerAccuracy = 1;
  		seekerMinRange = 1;
  		seekerMaxRange = 5000; //
  		defaultAttackProfile = "LIN";
  		attackProfiles[] = {"LIN"};
  	};
  };
};
