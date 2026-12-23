class CfgAmmo {
  class B_30mm_HE;
  class hct_30mm_shells_hedp : B_30mm_HE
  {
   //Ace Cfg
        ACE_caliber = 30.00;
        ACE_bulletLength = 104;
        ACE_bulletMass = 234;
        ACE_muzzleVelocityVariationSD = 0.37;
        ACE_ammoTempMuzzleVelocityShifts[] = {-27.20, -26.44, -23.76, -21.00, -17.54, -13.10, -7.95, -1.62, 6.24, 15.48, 27.75};
        ACE_ballisticCoefficients[] = {0.151};
        ACE_velocityBoundaries[]={};
        ACE_standardAtmosphere = "ICAO";
        ACE_dragModel = 1;
        ACE_muzzleVelocities[] = {805};
        ACE_barrelLengths[] = {1676};
        ace_vehicle_damage_incendiary = 0.7;

        ace_frag_enabled            = 1;
        ace_frag_skip               = 0;

        hit                         = 60;
        indirectHit                 = 20;
        indirectHitRange            = 3.5;
        typicalSpeed                = 800;
        maxspeed                    = 825;
        explosive                   = 0.8;

        airFriction                 = -0.00036;
        airlock                     = 0;
        irlock                      = 0;
        weaponType                  = "cannon";
        warheadName                 = "AP";

        //dual purpose warhead
        submunitionAmmo             ="ammo_Penetrator_30mm";
        submunitionDirectionType    ="SubmunitionModelDirection";
        submunitionInitSpeed        =1000;
        submunitionParentSpeedCoef  =0;
        submunitionInitialOffset[]  ={0,0,-0.2};
        triggerOnImpact             =1;
        deleteParentWhenTriggered   =0;

        soundsetbulletfly[]         = {"hct_soundset_cannon_flyby"};
        soundsetsoniccrack[]        = {"hct_soundset_cannon_flyby_1"};
        soundsetexplosion[]         = {"hct_soundset_cannon_explosion", "hct_soundset_cannon_explosion_echo"};
    };
};
