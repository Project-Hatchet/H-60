//A second copy of the settings the H-60 flies on, built from the same files as the aircraft's own,
//so the two always match as shipped. Never read by the aircraft: fn_configRun compares against it.
class hct_h60_shippedConfig {
    BMKHS_FM_OVERRIDE

    #include "bmkhs_uh60_config.hpp"
};

//helisim_mass.hpp defines these again for the aircraft's own copy
#undef SEAT_MASS_CREW
#undef SEAT_MASS_TROOP
#undef SEAT_DRIVER
#undef SEAT_TURRET
#undef SEAT_TROOP
#undef SEAT_CARGO
#undef SEATS_UH60M
#undef SEATS_MEDEVAC
#undef SEATS_S70I
#undef SEATS_SLICK
#undef SEATS_MH60M
#undef SEATS_DAP
