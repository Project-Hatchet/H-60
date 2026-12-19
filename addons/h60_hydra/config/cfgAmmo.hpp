class CfgAmmo {
  class MissileBase;
  class FlareCore;
  // Hydra 70 rockets. The base (flight, motor, sounds) and the M151 and M278 are the AH-64D's
  // (fza_275_*). The AH-64D has no M229 or M282: those two are our own values, scaled from the
  // M151 by warhead (10 lb M151, 17 lb M229, 13.9 lb M282).
  class HCT_Hydra_base: MissileBase {
    airLock = 0;
    irLock = 0;
    laserLock = 0;
    maneuvrability = 0;
    weaponLockSystem = 0;
    simulation = "shotRocket";
    manualControl = 0;
    maxControlRange = 0;
    ace_rearm_caliber = 70;
    ace_frag_skip = 1;
    soundfly[] = {"z\vtx\addons\uh60_weapons\audio\flyby\soundfly1.ogg", 1, 1, 400};
    soundsetexplosion[] = {"hct_rocket_explosion_soundset", "hct_soundset_hydra_explosion_stereo", "hct_shell_explosion_reverb_soundset"};
    soundsetsoniccrack[] = {"hct_soundset_hydra_flyby"};
    model = "\z\vtx\addons\h60_hydra\data\rockets\hydra_m151_wep.p3d";
    proxyShape = "\z\vtx\addons\h60_hydra\data\rockets\hydra_m151.p3d";
    explosionEffects = "GrenadeExplosion";
    effectsMissile = "hct_hydraEffect";
    effectsMissileInit = "";
    muzzleEffect = "";
    effectFly = "";
    hit = 30;
    indirectHit = 4;
    indirectHitRange = 2;
    aiAmmoUsageFlags = "128+512";
    allowAgainstInfantry = 1;
    cost = 75;
    aiRateOfFire = 0.3;
    aiRateOfFireDistance = 0;
    weaponType = "rocket";
    suppressionRadiusHit = 15;
    dangerRadiusHit = 40;
    initTime = 0.02;
    maxSpeed = 840;
    thrustTime = 0.5;
    thrust = 1700;
    fuseDistance = 75;
    airFriction = 0.05;
    // None, as on the AH-64D: the rocket's body keeps its launch direction, so side friction
    // would only lift the rocket in a way the real one is not lifted.
    sideAirFriction = 0;
    timeToLive = 17;
    whistleDist = 24;
    class CamShakeExplode {
      power = 16;
      duration = 1.8;
      frequency = 20;
    };
    class CamShakeHit {
      power = 80;
      duration = 0.6;
      frequency = 20;
    };
  };
  // M151 high explosive, 10 lb warhead
  class HCT_Hydra_M151: HCT_Hydra_base {
    ace_frag_skip = 0;
    hit = 60;
    indirectHit = 40;
    indirectHitRange = 13;
    suppressionRadiusHit = 20;
  };
  // M229 high explosive, 17 lb warhead
  class HCT_Hydra_M229: HCT_Hydra_M151 {
    model = "\z\vtx\addons\h60_hydra\data\rockets\hydra_m229_wep.p3d";
    proxyShape = "\z\vtx\addons\h60_hydra\data\rockets\hydra_m229.p3d";
    hit = 80;
    indirectHit = 60;
    indirectHitRange = 16;
    suppressionRadiusHit = 25;
  };
  // M282 high explosive incendiary, multi-purpose penetrator, 13.9 lb warhead
  class HCT_Hydra_M282: HCT_Hydra_M151 {
    hit = 120;
    indirectHit = 30;
    indirectHitRange = 8;
    ace_vehicle_damage_incendiary = 1;
  };
  // M278 infrared illumination: releases its flare after 5.4 s of flight
  class HCT_Hydra_M278: HCT_Hydra_base {
    model = "\z\vtx\addons\h60_hydra\data\rockets\hydra_m261_wep.p3d";
    proxyShape = "\z\vtx\addons\h60_hydra\data\rockets\hydra_m261.p3d";
    CraterEffects = "ATMissileCrater";
    submunitionAmmo = "HCT_Hydra_M278_flare";
    submunitionCount = 1;
    submunitionConeAngle = 0;
    deleteParentWhenTriggered = 1;
    triggerTime = 5.4;
    soundHit1[] = {"A3\sounds_f\dummysound.wss",2.5118864,1,5};
    multiSoundHit[] = {"soundHit1",1};
    aiAmmoUsageFlags = "1";
    allowAgainstInfantry = 0;
  };
  class HCT_Hydra_M278_flare: FlareCore {
    timeToLive = 100;
    model = "\A3\Weapons_F\Ammo\UGL_Flare";
    lightColor[] = {1,0.8,0.7,0.5};
    smokeColor[] = {1,1,1,0.4};
    effectFlare = "CounterMeasureFlare";
    brightness = 0.1;
    size = 3;
    triggerTime = 0.25;
    triggerSpeedCoef = 1;
    audibleFire = 20;
    irLight = 1;
    intensity = 300000;
  };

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
