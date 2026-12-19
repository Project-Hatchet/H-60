// Shared weapon sound classes, from the AH-64D (fza_ah64_controls). The weapon addons build their sound sets on these.
class CfgSoundShaders {
    class hct_sc_wire_flyby_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\flyby\wire_flyby_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\flyby\wire_flyby_2.ogg", 1}};
        volume = 1;
        range = 200;
        rangecurve = "hct_basic_vl_sin";
        frequency = "((speed factor [250, 990]) * 0.1) + 1.05";
        limitation = 1;
    };

    ///////////////////////////////////////////////////////////////////////
    //////////////////////////////EXPLOSIONS///////////////////////////////
    ///////////////////////////////////////////////////////////////////////

    class hct_rocket_explosion_close_distance_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\explosions\rockets\close_distance_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\close_distance_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\close_distance_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\close_distance_4.ogg", 1}};
        volume = 1.500000;
        range = 100;
        rangeCurve[] = {{0, 1}, {50, 0}};
    };
    class hct_rocket_explosion_medium_distance_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\explosions\rockets\medium_distance_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\medium_distance_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\medium_distance_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\medium_distance_4.ogg", 1}};
        volume = 1;
        range = 400;
        rangeCurve[] = {{0, 0}, {100, 1}, {400, 0}};
    };
    class hct_rocket_explosion_far_distance_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\explosions\rockets\far_distance_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\far_distance_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\far_distance_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\far_distance_4.ogg", 1}};
        volume = 1;
        range = 800;
        rangeCurve[] = {{0, 0}, {50, 0}, {400, 1}, {800, 0}};
    };
    class hct_rocket_explosion_very_far_distance_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\explosions\rockets\very_far_distance_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\very_far_distance_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\very_far_distance_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\rockets\very_far_distance_4.ogg", 1}};
        volume = 1;
        range = 3000;
        rangeCurve[] = {{0, 0}, {400, 0}, {800, 1}, {3000, 0}};
    };

    class hct_explosion_big_shockwave_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\explosions\shockwave\big_explosion_shockwave_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\shockwave\big_explosion_shockwave_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\shockwave\big_explosion_shockwave_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\shockwave\big_explosion_shockwave_4.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\shockwave\big_explosion_shockwave_5.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\shockwave\big_explosion_shockwave_6.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\shockwave\big_explosion_shockwave_7.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\shockwave\big_explosion_shockwave_8.ogg", 1}};
        volume = 1.500000;
        range = 65;
        limitation = 1;
    };

    class hct_small_explosion_close_distance_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\explosions\small\close_distance_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\small\close_distance_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\small\close_distance_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\explosions\small\close_distance_4.ogg", 1}};
        volume = 1;
        range = 100;
        rangeCurve[] = {{0, 1}, {50, 0}};
    };

    ///////////////////////////////////////////////////////////////////////
    //////////////////////////////DEBRIS///////////////////////////////////
    ///////////////////////////////////////////////////////////////////////

    class hct_small_debris_regular_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\debris\meadow_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\meadow_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\meadow_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\meadow_4.ogg", 1}};
        volume = "2*(1-houses)";
        range = 100;
        rangeCurve[] = {{0, 1}, {20, 0.250000}, {100, 0}};
        limitation = 1;
    };
    class hct_small_debris_houses_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\debris\houses_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\houses_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\houses_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\houses_4.ogg", 1}};
        volume = "2*houses";
        range = 100;
        rangeCurve[] = {{0, 1}, {20, 0.250000}, {100, 0}};
        limitation = 1;
    };

    class hct_big_debris_regular_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\debris\big\meadow_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\big\meadow_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\big\meadow_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\big\meadow_4.ogg", 1}};
        volume = "2*(1-houses)";
        range = 100;
        rangeCurve[] = {{0, 1}, {20, 0.250000}, {100, 0}};
        limitation = 1;
    };
    class hct_big_debris_houses_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\debris\big\houses_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\big\houses_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\big\houses_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\debris\big\houses_4.ogg", 1}};
        volume = "2*houses";
        range = 100;
        rangeCurve[] = {{0, 1}, {20, 0.250000}, {100, 0}};
        limitation = 1;
    };

    ///////////////////////////////////////////////////////////////////////
    //////////////////////////////ECHO/////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////

    class hct_explosion_echo_small_soundshader
    {
        samples[]  = {{"z\vtx\addons\uh60_weapons\audio\echo\explo_s_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\explo_s_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\explo_s_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\explo_s_4.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\explo_s_5.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\explo_s_6.ogg", 1}};
        volume = 5.000000;
        range = 1000;
        rangeCurve[] = {{0, 0}, {30, 1}, {1000, 0}};
    };
    class hct_explosion_echo_medium_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_4.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_5.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_6.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_7.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_8.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_9.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\medium\explo_m_10.ogg", 1}};
        volume = 5.000000;
        range = 1000;
        rangeCurve[] = {{0, 0}, {30, 1}, {1000, 0}};
    };
    class hct_explosion_echo_houses_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\echo\houses_1.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_2.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_3.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_4.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_5.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_6.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_7.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_8.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_9.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_10.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_11.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_12.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_13.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_14.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_15.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_16.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_17.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_18.ogg", 1}, {"z\vtx\addons\uh60_weapons\audio\echo\houses_19.ogg", 1}};
        volume = "5 * houses";
        range = 1000;
        rangeCurve[] = {{0, 0}, {30, 1}, {1000, 0}};
    };

    ///////////////////////////////////////////////////////////////////////
    //////////////////////////////REVERB///////////////////////////////////
    ///////////////////////////////////////////////////////////////////////

    class hct_shell_explosion_reverb_forest_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\echo\reflections\forest.ogg", 1}};
        volume = "forest";
        range = 500;
        limitation = 1;
        rangeCurve[] = {{0, 1}, {100, 0.500000}, {500, 0}};
    };
    class hct_shell_explosion_reverb_houses_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\echo\reflections\houses.ogg", 1}};
        volume = "houses";
        range = 500;
        limitation = 1;
        rangeCurve[] = {{0, 1}, {100, 0.500000}, {500, 0}};
    };
    class hct_shell_explosion_reverb_meadow_soundshader
    {
        samples[] = {{"z\vtx\addons\uh60_weapons\audio\echo\reflections\meadow.ogg", 1}};
        volume = "meadows max sea";
        range = 500;
        limitation = 1;
        rangeCurve[] = {{0, 1}, {100, 0.500000}, {500, 0}};
    };
};
