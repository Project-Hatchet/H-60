class CfgAmmo {
  class M_PG_AT;
  class HCT_APKWS: M_PG_AT
  {
  	displayName = "$STR_hct_h60_hydra_AGR20APKWS";
  	displayNameShort = "$STR_hct_h60_hydra_APKWS";
  	description = "$STR_hct_h60_hydra_AGR20AdvancedPrecisionKillWeaponSystemLaserGuide";
  	descriptionShort = "$STR_hct_h60_hydra_AGR20APKWSGuidedRocket";
  	irLock = 0;
  	laserLock = 0;
  	manualControl = 0;
  	maxSpeed = 300;
  	ace_rearm_caliber = 70;
  	soundfly[] = {"z\vtx\addons\uh60_weapons\audio\flyby\soundfly1.ogg", 1, 1, 400};
  	soundsetexplosion[] = {"hct_rocket_explosion_soundset", "hct_soundset_hydra_explosion_stereo", "hct_shell_explosion_reverb_soundset"};
  	soundsetsoniccrack[] = {"hct_soundset_hydra_flyby"};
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
