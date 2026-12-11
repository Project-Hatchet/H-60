/////////////////////////////////////////////////////////////////////////////////////////////
// Wheels ///////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Core runs the wheels; friction is the AH-64D's
//Memory LOD axles, stroke from Arma's old maxCompression / maxDroop

    class Wheels {
        brakeControl  = "parkBrake";
        muRoll        = 0.015;
        muBrake       = 0.8;
        muSide        = 0.7;
        muCastorFree  = 0.1;
        muCastorLocked = 0.8;   //the AH-64D's - the UH-60's is not sourced
        castorTrail   = 0.09;   //m, the AH-64D's - the UH-60's is not sourced
        castorPinAngle = 5.0;   //deg, the AH-64D's - the UH-60's is not sourced

        class Wheel01 {
            name       = "right main";
            position[] = { 1.333,  2.802, -1.411};
            extended[] = { 1.333,  2.802, -1.761};
            radius     = 0.310;
            braked     = 1;
            compressionSource = "wheel_dumper_r";
        };
        class Wheel02 {
            name       = "left main";
            position[] = {-1.355,  2.802, -1.411};
            extended[] = {-1.355,  2.802, -1.761};
            radius     = 0.310;
            braked     = 1;
            compressionSource = "wheel_dumper_l";
        };
        class Wheel03 {
            name       = "tail";
            position[] = {-0.004, -5.861, -1.449};
            extended[] = {-0.004, -5.861, -1.699};
            radius     = 0.222;
            castors    = 1;
            lockControl       = "tailWheelLock";
            animationSource   = "tailWheelCastor";
            compressionSource = "wheel_dumper_rear";
        };
    };
