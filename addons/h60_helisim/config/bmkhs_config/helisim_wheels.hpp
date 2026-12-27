/////////////////////////////////////////////////////////////////////////////////////////////
// Wheels ///////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Core runs the wheels; friction is the AH-64D's
//The axles follow the model: the Memory LOD axle (wheel_*_center) swung about its strut's pivot
//(wheel_1_1_damper_axis, wheel_2_1_damper_axis) to model.cfg's damper angles. extended[] at the
//extended angle, mains 0.31 and tail 0.07 rad down; position[] at static, both 0.2 rad up.
//A change to those angles changes these.

    class Wheels {
        brakeControl  = "parkBrake";
        weightOnWheels = "left main";   //the squat switch's wheel, by name. Flown on HeliSim 1.6.1 2026-12-27
        muRoll        = 0.015;
        muBrake       = 0.8;
        muSide        = 0.7;
        muCastorFree  = 0.1;
        muCastorLocked = 0.8;   //the AH-64D's - the UH-60's is not sourced
        castorTrail   = 0.09;   //m, the AH-64D's - the UH-60's is not sourced
        castorPinAngle = 5.0;   //deg, the AH-64D's - the UH-60's is not sourced

        class Wheel01 {
            name       = "right main";
            position[] = { 1.333,  2.762, -1.407};
            extended[] = { 1.333,  2.922, -1.776};
            radius     = 0.310;
            braked     = 1;
            compressionSource = "wheel_dumper_r";
        };
        class Wheel02 {
            name       = "left main";
            position[] = {-1.355,  2.762, -1.407};
            extended[] = {-1.355,  2.922, -1.776};
            radius     = 0.310;
            braked     = 1;
            compressionSource = "wheel_dumper_l";
        };
        class Wheel03 {
            name       = "tail";
            position[] = {-0.004, -5.963, -1.473};
            extended[] = {-0.004, -5.817, -1.705};
            radius     = 0.222;
            castors    = 1;
            lockControl       = "tailWheelLock";
            animationSource   = "tailWheelCastor";
            compressionSource = "wheel_dumper_rear";
        };
    };
