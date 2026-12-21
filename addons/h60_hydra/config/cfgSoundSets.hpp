// From the AH-64D (fza_ah64_hydra). The base classes are in h60_weapons (config\sounds).
class CfgSoundSets {
    class hct_basic_soundset;
    class hct_basic_soniccrack_soundset;
    class hct_soundset_hydra_flyby: hct_basic_soniccrack_soundset {
        soundShaders[] = {"hct_soundshader_hydra_flyby"};
        volumefactor = 1;
        soundshaderslimit = 2;
    };
    class hct_soundset_hydra_explosion_stereo {
        soundShaders[] = {"hct_soundshader_hydra_explosion_stereo", "hct_soundshader_hydra_explosion_distance"};
        volumefactor = 0.750000;
        volumecurve = "hct_basic_vl_sin";
        spatial = 1;
        doppler = 0;
        loop = 0;
        soundshaderslimit = 2;
        sound3dprocessingtype = "hct_exp_stereo_medium_prc";
        distancefilter = "hct_basic_lp_dia";
        frequencyrandomizer = 3;
        occlusionfactor = 0.250000;
        obstructionfactor = 0.250000;
    };
    class hct_soundset_hydra_explosion_small {
        soundShaders[] = {"hct_small_explosion_close_distance_soundshader", "hct_soundshader_hydra_explosion_medium_distance", "hct_soundshader_hydra_explosion_far_distance", "hct_soundshader_hydra_explosion_very_far_distance", "hct_small_debris_regular_soundshader", "hct_small_debris_houses_soundshader"};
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
    class hct_soundset_hydra_explosion {
        soundShaders[] = {"hct_soundshader_submunition_explosion", "hct_soundshader_submunition_explosion_distance"};
        volumefactor = 0.750000;
        volumecurve = "hct_basic_vl_sin";
        spatial = 1;
        doppler = 0;
        loop = 0;
        soundshaderslimit = 2;
        sound3dprocessingtype = "hct_exp_stereo_medium_prc";
        distancefilter = "hct_basic_lp_dia";
        frequencyrandomizer = 3;
        occlusionfactor = 0.250000;
        obstructionfactor = 0.250000;
    };
    class hct_soundset_hydra_explosion_reverb {
        soundshaders[] = {"hct_explosion_echo_small_soundshader", "hct_explosion_echo_houses_soundshader", "hct_soundshader_hydra_reverb_houses", "hct_soundshader_hydra_reverb_forest", "hct_soundshader_hydra_reverb_meadow"};
        volumefactor = 1.000000;
        volumecurve = "hct_fadeout_volumecurve";
        sound3dprocessingtype = "hct_explosion_tail_3dprocessor";
        distancefilter = "hct_explosion_tail_lowpass_filter";
        spatial = 1;
        doppler = 0;
        loop = 0;
        occlusionfactor = 0.100000;
        obstructionfactor = 0.100000;
        frequencyrandomizer = 2;
        soundshaderslimit = 2;
    };
    class hct_soundset_hydra_shot: hct_basic_soundset{
        soundShaders[] = {"hct_soundshader_hydra_shot_close","hct_soundshader_hydra_shot_close_distance","hct_soundshader_hydra_shot_medium_distance","hct_soundshader_hydra_shot_close_distance_pool","hct_soundshader_hydra_shot_far_distance_pool","hct_soundshader_hydra_shot_very_far_distance_pool"};
    };
};
