// Shared weapon sound classes, from the AH-64D (fza_ah64_controls). The weapon addons build their sound sets on these.
class CfgSound3DProcessors {

    class hct_weapons_3dprocessor
    {
        type = "panner";
        innerrange = 1;
        range = 500;
        rangecurve = "hct_weapons_processorcurve";
    };
    class hct_snaps_3dprocessor
    {
        type = "panner";
        innerrange = 0;
        range = 100;
        rangecurve = "hct_weapons_basic_volumecurve";
    };
    class hct_explosions_3dprocessor
    {
        type = "panner";
        innerrange = 10;
        range = 100;
        rangecurve = "hct_fadeout_volumecurve";
    };
    class hct_wpn_small_tl_prc
    {
        type = "panner";
        innerrange = 2;
        range = 500;
        rangecurve = "hct_wep_proc_pn_sin";
    };
    class hct_exp_stereo_medium_prc
    {
        type = "panner";
        innerrange = 30;
        range = 400;
        rangecurve = "hct_basic_vl_sin";
    };
    class hct_explosion_tail_3dprocessor
    {
        type = "panner";
        innerrange = 0;
        range = 200;
        rangecurve = "hct_fadeout_volumecurve";
    };
    class hct_exp_stereo_big_prc
    {
        type = "panner";
        innerrange = 75;
        range = 700;
        rangecurve = "hct_basic_vl_sin";
    };
};
