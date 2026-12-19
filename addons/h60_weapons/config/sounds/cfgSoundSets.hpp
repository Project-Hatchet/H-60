// Shared weapon sound classes, from the AH-64D (fza_ah64_controls). The weapon addons build their sound sets on these.
class CfgSoundSets {

    class hct_basic_soundset {
        soundShaders[] = {};
        volumefactor = 1;
        volumecurve = "hct_weapons_basic_volumecurve";
        sound3dprocessingtype = "hct_weapons_3dprocessor";
        distancefilter = "hct_weapons_lowpass_filter";
        spatial = 1;
        doppler = 0;
        loop = 0;
        soundshaderslimit = 1;
    };
    class hct_basic_soniccrack_soundset {
        soundShaders[] = {};
        volumefactor = 1;
        volumecurve = "hct_weapons_basic_volumecurve";
        sound3dprocessingtype = "hct_snaps_3dprocessor";
        distancefilter = "hct_weapons_lowpass_filter";
        spatial = 1;
        doppler = 0;
        loop = 0;
        soundshaderslimit = 2;
    };
    class hct_sc_wire_flyby_soundset: hct_basic_soniccrack_soundset {
        soundShaders[] = {"hct_sc_wire_flyby_soundshader"};
        volumefactor = 1;
        soundshaderslimit = 2;
    };

    ///////////////////////////////////////////////////////////////////////
    //////////////////////////////EXPLOSIONS///////////////////////////////
    ///////////////////////////////////////////////////////////////////////

    class hct_rocket_explosion_soundset {
        soundShaders[] = {"hct_rocket_explosion_close_distance_soundshader", "hct_rocket_explosion_medium_distance_soundshader", "hct_rocket_explosion_far_distance_soundshader", "hct_rocket_explosion_very_far_distance_soundshader", "hct_big_debris_regular_soundshader", "hct_big_debris_houses_soundshader"};
        volumefactor = 1.950000;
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

    ///////////////////////////////////////////////////////////////////////
    //////////////////////////////REVERB///////////////////////////////////
    ///////////////////////////////////////////////////////////////////////

    class hct_shell_explosion_reverb_soundset {
        soundShaders[] = {"hct_explosion_echo_medium_soundshader", "hct_explosion_echo_houses_soundshader", "hct_explosion_big_shockwave_soundshader", "hct_shell_explosion_reverb_houses_soundshader", "hct_shell_explosion_reverb_forest_soundshader", "hct_shell_explosion_reverb_meadow_soundshader"};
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
};
