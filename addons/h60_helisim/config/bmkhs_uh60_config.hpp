class BMKHS_HeliSim {
    useSystems = 1;

    //Core turns and moves the aircraft itself in flight, from its own forces and inertia[] (helisim_mass.hpp)
    useCoreRigidBody = 1;

    numEngines = 2;

    #include "bmkhs_config\helisim_airfoils.hpp"
    #include "bmkhs_config\helisim_components.hpp"
    #include "bmkhs_config\helisim_controls.hpp"
    #include "bmkhs_config\helisim_engine.hpp"
    #include "bmkhs_config\helisim_flightControls.hpp"
    #include "bmkhs_config\helisim_fuel.hpp"
    #include "bmkhs_config\helisim_fuselage.hpp"
    #include "bmkhs_config\helisim_mass.hpp"
    #include "bmkhs_config\helisim_misc.hpp"
    #include "bmkhs_config\helisim_rotor.hpp"
    #include "bmkhs_config\helisim_simpleRotor.hpp"
    #include "bmkhs_config\helisim_wheels.hpp"
    #include "bmkhs_config\helisim_wings.hpp"
};
