// Countermeasures: the H-60's own dispensers, one cartridge a shot, so that the crew's arming,
// the dispense programs and the direction they leave in can be scripted (fnc_cmFired).
// Their sound is played there too: a shot stopped by SAFE must not be heard.
class CfgAmmo {
    class CMflare_Chaff_Ammo;
    class hct_ammo_chaff: CMflare_Chaff_Ammo {
        weaponLockSystem = 8; // radar only; Arma's own also draws off heat seekers
    };
};

class CfgMagazines {
    class 60Rnd_CMFlare_Chaff_Magazine;
    class hct_30Rnd_chaff: 60Rnd_CMFlare_Chaff_Magazine { // one bucket, on the left
        author = "Project Hatchet Studios";
        displayName = "$STR_hct_h60_weapons_Chaff";
        ammo = "hct_ammo_chaff";
        count = 30;
    };
    class hct_60Rnd_chaff: hct_30Rnd_chaff { // a bucket on each side
        count = 60;
    };
};

class CfgWeapons {
    class SmokeLauncher;
    class CMFlareLauncher: SmokeLauncher {
        class Single;
        class AIBurst;
    };
    class hct_wpn_flareLauncher: CMFlareLauncher {
        author = "Project Hatchet Studios";
        modes[] = {"Single", "AIBurst"};
        class Single: Single {
            multiplier = 1;
            reloadTime = 0.03; // under CM_BUCKET_GAP
            sounds[] = {};
        };
        class AIBurst: AIBurst {
            sounds[] = {};
        };
    };
    class hct_wpn_chaffLauncher: hct_wpn_flareLauncher {
        displayName = "$STR_hct_h60_weapons_Chaff";
        magazines[] = {"hct_30Rnd_chaff", "hct_60Rnd_chaff"};
    };
    #include "weaponActionSwitch.hpp"
};
