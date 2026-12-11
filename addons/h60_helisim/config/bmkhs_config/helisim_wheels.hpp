/////////////////////////////////////////////////////////////////////////////////////////////
// Wheels ///////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Arma runs the wheels; friction is the AH-64D's
//Wheels drawn and the squat switch, no forces: Memory LOD axles, stroke from Arma's maxCompression / maxDroop

    class Wheels {
        hasArmaWheels = 1;
        brakeControl  = "parkBrake";
        muRoll        = 0.015;
        muBrake       = 0.8;
        muSide        = 0.7;

        class Wheel01 {
            name       = "right main";
            position[] = { 1.333,  2.802, -1.411};
            extended[] = { 1.333,  2.802, -1.761};
            radius     = 0.310;
        };
        class Wheel02 {
            name       = "left main";
            position[] = {-1.355,  2.802, -1.411};
            extended[] = {-1.355,  2.802, -1.761};
            radius     = 0.310;
        };
        class Wheel03 {
            name       = "tail";
            position[] = {-0.004, -5.861, -1.449};
            extended[] = {-0.004, -5.861, -1.699};
            radius     = 0.222;
        };
    };
