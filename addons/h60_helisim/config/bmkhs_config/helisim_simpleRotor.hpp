/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Simple //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

//Geometry is the UH-60's. Main rotor solved in Core's airframe.py rig: sea level, 15 C,
//CoM [0.028, 1.787, 0.300]. Disc tilt values are the AH-64D's. Fitted whole on Core's rigid body:
//Core's python/dev/fits/uh60.txt and uh60_targets.txt.
//If pedal yaw comes out reversed, flip the tail liftCoefTable signs.

    numSimpleRotors = 2;
    nrLimits[]         = {0.90, 1.05, 1.10, 1.10};
    nrLimitsPowerOn[]  = {0.95, 1.01, 1.07, 1.07};    //fn_updateLimits
    nrLimitsPowerOff[] = {0.90, 1.05, 1.10, 1.10};
    //Cyclic lift coefficients against collective - {scale at the floor, collective at the floor, collective at full}
    cyclicFade[]       = {0.5, 0.20, 0.30};
    //Gross mass the main rotor tables were fitted at - 18,000 lb. Core adjusts lift for weight from it.
    fitGrossMass       = 8165; //kg
    //The turn rates, deg/s at full control, the SAS off, at fitGrossMass: pitchRate and rollRate in the main rotor, yawRate, the hover
    //against the torque, in the tail. The tools tune to them, and a held key asks them, a tap a quarter. A new number needs a refit.
    //Core writes them to the RPT beside what is typical of the class, pitch / roll / yaw: cargo 10-20 / 20-40 / 20-40,
    //utility 20-35 / 40-65 / 40-60, light 30-45 / 50-80 / 50-80, attack 35-55+ / 70-110+ / 60-95+.
    rateClass          = "utility";
    class SimpleRotors {
        class SimpleRotor01 {
            type             = "main";
            pitchRate        = 80;        //deg/s
            rollRate         = 80;
            direction        = "ccw";
            damageRole       = "mainRotor";
            numBlades        = 4;
            pivot[]          = {0.00, 1.81, 1.50};
            rotation[]       = {-3.00, 0.00, 0.00};   //3 deg forward
            mastLength       = 0.00;      //m
            gearRatio        = 80.99;
            torqueTau        = 0.10;      //s

            bladeRadius      = 8.178;     //m
            bladeChord       = 0.527;     //m
            bladeMass        = 107.226;    //kg

            pitchFlapMin     = -10.0;     //deg
            pitchFlapMid     =   0.0;
            pitchFlapMax     =  20.0;
            rollFlapMin      = -10.5;
            rollFlapMid      =   0.0;
            rollFlapMax      =   7.0;

            coneAngle        = 7.5;   //deg at full collective - 4.4 in the hover, from the blade's Lock number (8.19)
            //The cyclic's lift, stick by airspeed: full stick turns it 80 deg/s in pitch and 80 in roll, SAS off, the same at every
            //speed - ratefit.py. The author, 2026-12-27, on Core's rotor damping of that day. Flown 2026-12-27
            pitchLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.1934, 0.1970, 0.2005, 0.2101, 0.2149, 0.2175, 0.2186, 0.2177, 0.2149}
            ,{ 0.00, 0.1934, 0.1970, 0.2005, 0.2101, 0.2149, 0.2175, 0.2186, 0.2177, 0.2149}
            ,{ 1.00, 0.1934, 0.1970, 0.2005, 0.2101, 0.2149, 0.2175, 0.2186, 0.2177, 0.2149}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0879, 0.0865, 0.0850, 0.0843, 0.0840, 0.0850, 0.0869, 0.0874, 0.0881}
            ,{ 0.00, 0.0879, 0.0865, 0.0850, 0.0843, 0.0840, 0.0850, 0.0869, 0.0874, 0.0881}
            ,{ 1.00, 0.0879, 0.0865, 0.0850, 0.0843, 0.0840, 0.0850, 0.0869, 0.0874, 0.0881}
            };
            gndEffValue      = 1.280;   //the hub at the ground, fading to 1.0 one rotor diameter up
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;    //per fpm of descent
            //Side force to the retreating side, {in-plane airspeed kt, fraction of thrust} - sidefit.py:
            //hover 2.4 deg left side low; ball centered 21 / 2.5 / -0.5 deg of sideslip at 40 / 70 / 90 kt and up. Flown 2026-12-27
            sideForceCorrection[] =
            {
             {  0, 0.02441}
            ,{ 40, 0.02455}
            ,{ 70, 0.03788}
            ,{ 90, 0.05243}
            ,{100, 0.06009}
            ,{120, 0.07901}
            ,{130, 0.09078}
            ,{140, 0.10460}
            };

            //Airfoil-style collective shape: lift rises in a straight line to its peak at 0.85, then
            //falls off; drag bends up through the hover points and climbs past the peak. Sea level,
            //15 C, OGE: 18,000 lb 0.603 / 81%, 22,000 lb 0.759 / 105%, 23,500 lb 0.818 / 115%.
            //Each airspeed column (one per power curve point, kt) scales that shape: drag held, bar a
            //5% fall through ETL, flat to max range (129 kt), so a collective is a torque; lift solved so
            //18,000 lb flies the power curve. Generated by Core's
            //python/dev/rotortables.py from python/dev/fits/uh60_targets.txt; 150 kt and up is extrapolated, not fitted.
            //Flown 2026-12-27, to 127 kt. Full-down
            //collective falls from the hover's idle torque to 1/36 of it by 60 kt, so power-on autos
            //overrun the engines.
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     68,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0385, 0.0421, 0.0485, 0.0560, 0.0636, 0.0687, 0.0753, 0.0796, 0.0807, 0.0868, 0.0924, 0.0927, 0.0927, 0.0880, 0.0812, 0.0752, 0.0692, 0.0632, 0.0512}
            ,{0.850, 0.3632, 0.3968, 0.4574, 0.5287, 0.6001, 0.6479, 0.7101, 0.7505, 0.7615, 0.8185, 0.8716, 0.8741, 0.8747, 0.8297, 0.7657, 0.7092, 0.6527, 0.5962, 0.4832}
            ,{0.900, 0.3476, 0.3797, 0.4377, 0.5060, 0.5743, 0.6200, 0.6796, 0.7182, 0.7288, 0.7833, 0.8341, 0.8365, 0.8371, 0.7941, 0.7328, 0.6787, 0.6247, 0.5706, 0.4624}
            ,{0.950, 0.3207, 0.3504, 0.4039, 0.4668, 0.5299, 0.5721, 0.6270, 0.6627, 0.6724, 0.7227, 0.7696, 0.7718, 0.7723, 0.7327, 0.6761, 0.6262, 0.5764, 0.5265, 0.4267}
            ,{1.000, 0.2782, 0.3039, 0.3504, 0.4050, 0.4597, 0.4963, 0.5439, 0.5749, 0.5833, 0.6270, 0.6677, 0.6696, 0.6700, 0.6356, 0.5865, 0.5433, 0.5000, 0.4567, 0.3701}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     68,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0078, 0.0039, 0.0020, 0.0013, 0.0007, 0.0004, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002}
            ,{0.603, 0.0336, 0.0332, 0.0326, 0.0322, 0.0319, 0.0319, 0.0319, 0.0319, 0.0319, 0.0319, 0.0319, 0.0319, 0.0319, 0.0319, 0.0321, 0.0336, 0.0336, 0.0336, 0.0336}
            ,{0.759, 0.0440, 0.0435, 0.0427, 0.0421, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0420, 0.0440, 0.0440, 0.0440, 0.0440}
            ,{0.850, 0.0507, 0.0501, 0.0492, 0.0485, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0484, 0.0507, 0.0507, 0.0507, 0.0507}
            ,{0.900, 0.0659, 0.0652, 0.0640, 0.0630, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0629, 0.0659, 0.0659, 0.0659, 0.0659}
            ,{0.950, 0.0912, 0.0902, 0.0886, 0.0873, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0871, 0.0912, 0.0912, 0.0912, 0.0912}
            ,{1.000, 0.1318, 0.1303, 0.1280, 0.1261, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1258, 0.1318, 0.1318, 0.1318, 0.1318}
            };
        };

        class SimpleRotor02 {
            type             = "tail";
            yawRate          = 80;        //deg/s, one second after full pedal
            direction        = "ccw";
            damageRole       = "tailRotor";
            numBlades        = 4;
            pivot[]          = {0.35, -7.99, 1.77};
            rotation[]       = {0.00, 70.00, 0.000};
            mastLength       = 0.00;     //m
            gearRatio        = 17.57;
            torqueTau        = 0.10;      //s

            bladeRadius      = 1.676;     //m
            bladeChord       = 0.247;     //m
            bladeMass        = 7.018;     //kg

            pitchFlapMin     = 0.0;
            pitchFlapMid     = 0.0;
            pitchFlapMax     = 0.0;
            rollFlapMin      = 0.0;
            rollFlapMid      = 0.0;
            rollFlapMax      = 0.0;

            coneAngle        = 0.0;
            gndEffValue      = 1.0;
            reacTqScalar     = 1.00;
            autoTorque       = 0.0;

            //The tail rotor command is the table key: pedal and mixes, -1 / +1 the head's 36.5 / 4.5 deg stops
            //(ControlMixing). Fitted by tailfit.py at 18,000 lb, sea level, 15 C: the pedal at its stop has an OGE hover turning 80 deg/s against the torque one second later, SAS off, the author, 2026-12-27; zero pedal
            //cancels the fly torque on the ground, the collective full down; an OGE hover at 18,250 lb is centered on CollectiveToYaw,
            //neutral again at 90 kt, 0.25 left at 140. Flown 2026-12-27.
            liftCoefTable[] =
            {
             {"A/S",       0,      10,      20,      30,      40,      50,      60,      70,      80,      90,     100,     110,     120,     130,     140}
            ,{-1.00,  1.0730,  1.0644,  1.0182,  0.9483,  1.4855,  1.1608,  0.9993,  0.9199,  0.7963,  0.7250,  0.6947,  0.6359,  0.5989,  0.5305,  0.4659}
            ,{ 0.00,  0.3620,  0.3636,  0.3511,  0.3303,  0.5512,  0.4179,  0.3459,  0.3022,  0.2364,  0.1892,  0.1552,  0.1088,  0.0695,  0.0237, -0.0110}
            ,{ 1.00, -0.3489, -0.3371, -0.3160, -0.2877, -0.3831, -0.3250, -0.3074, -0.3156, -0.3236, -0.3466, -0.3843, -0.4184, -0.4599, -0.4832, -0.4879}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140}
            ,{-1.00, 0.0615, 0.0571, 0.0528, 0.0482, 0.0660, 0.0536, 0.0471, 0.0436, 0.0386, 0.0371, 0.0326, 0.0304, 0.0286, 0.0256, 0.0244}
            ,{ 0.00, 0.0323, 0.0314, 0.0301, 0.0298, 0.0372, 0.0323, 0.0293, 0.0276, 0.0262, 0.0260, 0.0224, 0.0220, 0.0217, 0.0216, 0.0220}
            ,{ 1.00, 0.0191, 0.0198, 0.0205, 0.0210, 0.0228, 0.0219, 0.0209, 0.0198, 0.0204, 0.0206, 0.0174, 0.0178, 0.0180, 0.0193, 0.0205}
            };
        };
    };
