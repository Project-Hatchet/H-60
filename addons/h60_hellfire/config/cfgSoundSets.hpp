// From the AH-64D (fza_ah64_hellfire). The base classes are in h60_weapons (config\sounds).
class CfgSoundSets {

    class hct_basic_soundset;
    class hct_soundset_hellfire_explosion {
        soundShaders[] = {"hct_soundshader_hellfire_explosion_stereo", "hct_soundshader_hellfire_explosion_distance"};
        volumefactor = 0.750000;
        volumecurve = "hct_basic_vl_sin";
        spatial = 1;
        doppler = 0;
        loop = 0;
        soundshaderslimit = 2;
        sound3dprocessingtype = "hct_exp_stereo_big_prc";
        distancefilter = "hct_basic_lp_dia";
        frequencyrandomizer = 3;
        occlusionfactor = 0.250000;
        obstructionfactor = 0.250000;
    };
    class hct_soundset_hellfire_shot: hct_basic_soundset {
        soundShaders[] = {"hct_soundshader_hellfire_close","hct_soundshader_hellfire_close_distance","hct_soundshader_hellfire_medium_distance","hct_soundshader_hellfire_close_distance_pool","hct_soundshader_hellfire_far_distance_pool","hct_soundshader_hellfire_very_far_distance_pool"};
    };
};
