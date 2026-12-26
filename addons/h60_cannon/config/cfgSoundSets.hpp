// From the AH-64D (fza_ah64_cannon). The base classes are in h60_weapons (config\sounds).
class CfgSoundSets {
    class hct_basic_soundset;
    class hct_basic_soniccrack_soundset;
    class hct_soundset_cannon_flyby: hct_basic_soniccrack_soundset {
        soundShaders[]  = {"hct_soundshader_cannon_flyby"};
        volumefactor = 1;
        soundshaderslimit = 2;
    };
    class hct_soundset_cannon_flyby_1: hct_basic_soniccrack_soundset {
        soundShaders[] = {"hct_soundshader_cannon_sonic_crack_close", "hct_soundshader_cannon_sonic_crack_medium", "hct_soundshader_cannon_sonic_crack_far"};
    };
    class hct_soundset_cannon_explosion {
        soundShaders[] = {"hct_soundshader_cannon_explosion_close_distance", "hct_soundshader_cannon_explosion_medium_distance", "hct_soundshader_cannon_explosion_far_distance", "hct_small_debris_regular_soundshader", "hct_small_debris_houses_soundshader"};
        volumefactor = 1.500000;
        volumecurve = "hct_explosions_volumecurve";
        sound3dprocessingtype = "hct_explosions_3dprocessor";
        distancefilter = "hct_explosions_lowpass_filter";
        spatial = 1;
        doppler = 0;
        loop = 0;
        occlusionfactor = 0.100000;
        obstructionfactor = 0.100000;
        frequencyrandomizer = 3;
    };
    class hct_soundset_cannon_explosion_echo {
        soundShaders[] = {"hct_explosion_echo_small_soundshader", "hct_explosion_echo_houses_soundshader"};
        volumefactor = 1.400000;
        volumecurve = "hct_basic_vl_sin";
        volumerandomizer = 0.500000;
        sound3dprocessingtype = "hct_wpn_small_tl_prc";
        spatial = 1;
        doppler = 0;
        loop = 0;
        distancefilter = "hct_wpn_echo_lp_dia";
        frequencyrandomizer = 2;
        soundshaderslimit = 2;
        occlusionfactor = 0.200000;
        obstructionfactor = 0;
    };
    class hct_soundset_cannon_shot: hct_basic_soundset {
        soundShaders[] = {"hct_soundshader_cannon_close","hct_soundshader_cannon_close_distance","hct_soundshader_cannon_medium_distance","hct_soundshader_cannon_close_distance_pool","hct_soundshader_cannon_far_distance_pool","hct_soundshader_cannon_very_far_distance_pool"};
    };
};
