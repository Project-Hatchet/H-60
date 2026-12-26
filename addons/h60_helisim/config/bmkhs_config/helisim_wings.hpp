    class Wings {
        class Wing01 {
            name           = "stabilator";
            facing         = "up";
            numElements    = 5;
            airfoil        = "NACA 0012";
            chordLinePos   = 0.25;
            //Rotor downwash, {airspeed kt, fpm}: to 100 kt what the schedule lines up with (airspeed x tan of
            //its incidence), above it 3.0 x the rotor's mean induced velocity, as the schedule shows at 100 kt
            downwashTable[] =
            {
              {   0,     0}
             ,{  30,  2549}
             ,{  40,  3400}
             ,{  50,  3770}
             ,{57.5,  3709}
             ,{  80,  2949}
             ,{82.5,  2837}
             ,{ 100,  1785}
             ,{ 120,  1486}
             ,{ 140,  1276}
             ,{ 180,   992}
            };
            dynPressureRatio = 0.4;   //the tail's dynamic pressure over the free stream's (NASA TM 85890)
            panels[] =
            {
              {{ -2.090, -7.041, -0.084},{  2.090, -7.041, -0.084},{  2.090, -8.141, -0.084},{ -2.090, -8.141, -0.084}}
            };
        };
        class Wing02 {
            name           = "verticalFin";
            facing         = "right";
            numElements    = 5;
            airfoil        = "NACA 4412";
            chordLinePos   = 0.25;
            downwashTable[]  = {};
            dynPressureRatio = 1.0;
            panels[] =
            {
              {{ -0.063, -7.898,  1.600},{  0.031, -6.101, -0.400},{ -0.031, -7.299, -0.400},{ -0.110, -8.797,  1.600}}
            };
        };
    };

    //Stabilator incidence, deg TE down negative - first row airspeed, kt. One row under it: no collective term.
    //Placard: 40 at 45, 30 at 60, 20 at 80, 10 at 100, 0 at 150.
    heliSimStabTable[] =    {
                         {"A/S", 30.00,  40.00,  50.00,  57.50,  80.00,  82.50, 100.00, 115.00, 120.00, 140.00, 150.00, 160.00, 165.00, 180.00}
                        ,{0.00, -40.00, -40.00, -36.67, -32.50, -20.00, -18.75, -10.00,  -7.00,  -6.00,  -2.00,   0.00,   0.00,   0.00,   0.00}
                        };
