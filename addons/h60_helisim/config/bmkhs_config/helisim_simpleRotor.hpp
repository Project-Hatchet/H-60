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
            //The cyclic's lift, stick by airspeed: full stick has it turning 80 deg/s in pitch and 80 in roll one second later, SAS off, the same at every
            //speed - ratefit.py, the mean of the two ways. The author's rates, 2026-12-27. Flown 2026-12-27
            pitchLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.1177, 0.1218, 0.1376, 0.1604, 0.1558, 0.1543, 0.1496, 0.1460, 0.1460}
            ,{ 0.00, 0.1177, 0.1218, 0.1376, 0.1604, 0.1558, 0.1543, 0.1496, 0.1460, 0.1460}
            ,{ 1.00, 0.1177, 0.1218, 0.1376, 0.1604, 0.1558, 0.1543, 0.1496, 0.1460, 0.1460}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0902, 0.0879, 0.0942, 0.0864, 0.0843, 0.0835, 0.0822, 0.0823, 0.0825}
            ,{ 0.00, 0.0902, 0.0879, 0.0942, 0.0864, 0.0843, 0.0835, 0.0822, 0.0823, 0.0825}
            ,{ 1.00, 0.0902, 0.0879, 0.0942, 0.0864, 0.0843, 0.0835, 0.0822, 0.0823, 0.0825}
            };
            gndEffValue      = 1.280;   //the hub at the ground, fading to 1.0 one rotor diameter up
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;    //per fpm of descent
            //Side force to the retreating side, {in-plane airspeed kt, fraction of thrust} - sidefit.py:
            //hover 2.4 deg left side low; ball centered 21 / 2.5 / -0.5 deg of sideslip at 40 / 70 / 90 kt and up. Refitted and flown 2026-12-27
            sideForceCorrection[] =
            {
             {  0, 0.02432}
            ,{ 40, 0.02445}
            ,{ 70, 0.03775}
            ,{ 90, 0.05240}
            ,{100, 0.06012}
            ,{120, 0.07940}
            ,{130, 0.09125}
            ,{140, 0.10530}
            };

            //Airfoil-style collective shape: lift rises in a straight line to its peak at 0.85, then
            //falls off; drag bends up through the hover points and climbs past the peak. Sea level,
            //15 C, OGE: 18,000 lb 0.603 / 81%, 22,000 lb 0.760 / 105%, 23,500 lb 0.818 / 115%.
            //Each airspeed column (one per power curve point, kt) scales that shape: drag held, bar a
            //5% fall through ETL, flat to max range (129 kt), so a collective is a torque; lift solved so
            //18,000 lb flies the power curve. Generated by Core's
            //python/dev/rotortables.py from python/dev/fits/uh60_targets.txt; 150 kt and up is extrapolated, not fitted.
            //Refitted and flown 2026-12-27. Full-down
            //collective falls from the hover's idle torque to 1/36 of it by 60 kt, so power-on autos
            //overrun the engines.
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     68,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0385, 0.0422, 0.0489, 0.0564, 0.0645, 0.0694, 0.0757, 0.0796, 0.0807, 0.0855, 0.0895, 0.0876, 0.0850, 0.0781, 0.0696, 0.0634, 0.0573, 0.0511, 0.0389}
            ,{0.850, 0.3632, 0.3984, 0.4610, 0.5325, 0.6081, 0.6545, 0.7142, 0.7513, 0.7611, 0.8065, 0.8448, 0.8265, 0.8018, 0.7365, 0.6564, 0.5984, 0.5405, 0.4825, 0.3666}
            ,{0.900, 0.3476, 0.3813, 0.4411, 0.5096, 0.5819, 0.6264, 0.6835, 0.7190, 0.7284, 0.7718, 0.8084, 0.7910, 0.7673, 0.7049, 0.6281, 0.5727, 0.5172, 0.4618, 0.3509}
            ,{0.950, 0.3207, 0.3518, 0.4070, 0.4702, 0.5369, 0.5780, 0.6306, 0.6634, 0.6720, 0.7121, 0.7459, 0.7298, 0.7080, 0.6504, 0.5796, 0.5284, 0.4772, 0.4261, 0.3237}
            ,{1.000, 0.2782, 0.3052, 0.3531, 0.4079, 0.4658, 0.5014, 0.5471, 0.5755, 0.5830, 0.6178, 0.6471, 0.6331, 0.6142, 0.5642, 0.5028, 0.4584, 0.4140, 0.3696, 0.2808}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     68,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0078, 0.0039, 0.0020, 0.0013, 0.0007, 0.0004, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002}
            ,{0.603, 0.0334, 0.0331, 0.0325, 0.0320, 0.0318, 0.0318, 0.0318, 0.0318, 0.0318, 0.0318, 0.0318, 0.0318, 0.0318, 0.0318, 0.0319, 0.0334, 0.0334, 0.0334, 0.0334}
            ,{0.760, 0.0440, 0.0435, 0.0427, 0.0421, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0420, 0.0440, 0.0440, 0.0440, 0.0440}
            ,{0.850, 0.0507, 0.0501, 0.0492, 0.0485, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0482, 0.0484, 0.0507, 0.0507, 0.0507, 0.0507}
            ,{0.900, 0.0659, 0.0652, 0.0640, 0.0631, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0626, 0.0629, 0.0659, 0.0659, 0.0659, 0.0659}
            ,{0.950, 0.0913, 0.0902, 0.0886, 0.0873, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0867, 0.0871, 0.0913, 0.0913, 0.0913, 0.0913}
            ,{1.000, 0.1318, 0.1304, 0.1280, 0.1261, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1252, 0.1258, 0.1318, 0.1318, 0.1318, 0.1318}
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
            //neutral again at 90 kt, 0.25 left at 140. Refitted and flown 2026-12-27.
            liftCoefTable[] =
            {
             {"A/S",       0,      10,      20,      30,      40,      50,      60,      70,      80,      90,     100,     110,     120,     130,     140}
            ,{-1.00,  1.0673,  1.0586,  1.0127,  0.9434,  1.4775,  1.1545,  0.9940,  0.9152,  0.7923,  0.7214,  0.6912,  0.6327,  0.5960,  0.5281,  0.4637}
            ,{ 0.00,  0.3603,  0.3625,  0.3497,  0.3285,  0.5487,  0.4160,  0.3442,  0.3004,  0.2349,  0.1878,  0.1540,  0.1077,  0.0686,  0.0224, -0.0121}
            ,{ 1.00, -0.3466, -0.3337, -0.3132, -0.2865, -0.3801, -0.3224, -0.3055, -0.3144, -0.3225, -0.3457, -0.3831, -0.4174, -0.4587, -0.4834, -0.4878}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140}
            ,{-1.00, 0.0613, 0.0569, 0.0526, 0.0481, 0.0658, 0.0534, 0.0470, 0.0435, 0.0385, 0.0370, 0.0325, 0.0304, 0.0286, 0.0256, 0.0244}
            ,{ 0.00, 0.0323, 0.0314, 0.0301, 0.0298, 0.0372, 0.0323, 0.0293, 0.0276, 0.0262, 0.0260, 0.0224, 0.0220, 0.0217, 0.0216, 0.0220}
            ,{ 1.00, 0.0191, 0.0199, 0.0205, 0.0210, 0.0228, 0.0219, 0.0209, 0.0198, 0.0204, 0.0206, 0.0174, 0.0178, 0.0180, 0.0193, 0.0205}
            };
        };
    };
