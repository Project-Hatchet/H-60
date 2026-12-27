/////////////////////////////////////////////////////////////////////////////////////////////
// Flight Controls //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
    inputLagValue     = 0.95;
    //Auto taxi pitch floor
    autoTaxiPitchFloor = -1.5;    //deg - shallow for the DAP's refuel probe, which meets the ground nose low

/////////////////////////////////////////////////////////////////////////////////////////////
// Control Mixing ///////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
    //Each mix adds control travel to one rotor axis, from one control's position.
    //  source     - "collective" (0..1) or "pedal" (-1..1, + right; the pilot's, over its trim)
    //  target     - "pitch" (+ fwd), "roll" (+ left) or "yaw" (+ right pedal)
    //  table[]    - {{source position, added travel}, ...}
    //  gate[]     - optional, all must hold - same form as component gates. No gate:
    //               mechanical, always applied.
    //  airspeed[] - optional, {{knots, scale}, ...}
    //The mixing unit, NASA CR-166309 figs. 5.1.6(a)-(d) and NASA TM-85890 table 2, on the real
    //travels (CR-166309 fig. 6.3.1): collective 10 in = 0..1, cyclic +/-5 in and pedal +/-2.69 in
    //= -1..1. The tail rotor command's -1..1 is the head's 36.5 / 4.5 deg stops (CR-166309 p. 5.5-20).
    //CollectiveAirspeedToYaw is not sourced yet.
    class ControlMixing {
        //0.29 deg B1s per deg of collective pitch: fwd cyclic with collective
        class CollectiveToPitch {
            source  = "collective";
            target  = "pitch";
            table[] = {
                { 0.0,  0.000},
                { 1.0,  0.328}
            };
        };
        //Aft cyclic with collective, against the canted tail rotor's nose-down push: a centered stick holds an OGE hover at 18,250 lb.
        //It fades as the tail unloads, gone by 90 kt. Not the mixing unit's. Flown 2026-12-27.
        class CollectiveTailCantToPitch {
            source  = "collective";
            target  = "pitch";
            table[] = {
                { 0.0,  0.000},
                { 1.0, -0.5650}
            };
            airspeed[] = {
                { 0, 1.00},
                {20, 0.87},
                {40, 0.86},
                {60, 0.60},
                {80, 0.26},
                {90, 0.00}
            };
        };
        //Tail rotor pitch 7.0 deg + 16 deg per collective - 14.9 deg per pedal, on the 36.5 / 4.5 deg
        //stops: the base and the collective part. The pedal's part is the pedal plus PedalToYaw.
        //Centered pedals hold an OGE hover at 18,250 lb, solved in the rig: 1.06 from down to full, the mixing unit's 1.00 ({0, 0.844}, {1, -0.156}). Flown 2026-12-27.
        class CollectiveToYaw {
            source  = "collective";
            target  = "yaw";
            table[] = {
                { 0.0,  0.422},
                { 1.0, -0.6409}
            };
        };
        //-0.16 deg A1s per deg of collective pitch: left cyclic with collective
        class CollectiveToRoll {
            source  = "collective";
            target  = "roll";
            table[] = {
                { 0.0,  0.000},
                { 1.0,  0.320}
            };
        };
        //Aft cyclic with left pedal. 0.2 of the mixing unit's 0.309: at full value auto pedal's stroke
        //through 50 kt pitched the nose up past the attitude hold (fits/uh60.txt, 2026-12-10)
        class YawToPitch {
            source  = "pedal";
            target  = "pitch";
            table[] = {
                {-1.0, -0.060},
                { 1.0,  0.060}
            };
        };
        //The pedal moves the tail rotor 14.9 deg of the stops' 16 per unit: 0.931
        class PedalToYaw {
            source  = "pedal";
            target  = "yaw";
            table[] = {
                {-1.0,  0.069},
                { 1.0, -0.069}
            };
        };
        //No.2 FCC through the yaw trim actuator, on top of collective to yaw. Full mixing
        //0 to 40 kt, decreasing to none at 100 kt. Needs the FMC yaw channel and DC power.
        class CollectiveAirspeedToYaw {
            source     = "collective";
            target     = "yaw";
            table[]    = {
                {0.0, 0.000},
                {1.0, 0.000}
            };
            airspeed[] = {
                {  0, 1.0},
                { 40, 1.0},
                {100, 0.0}
            };
            gate[]     = {"bmkhs_fmcYawOn", "bmkhs_dcBusOn"};
        };
    };

/////////////////////////////////////////////////////////////////////////////////////////////
// Trim             /////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Field reference: \bmkhs_helisim\fmc.hpp. The trim actuators are electric.
    class Trim {
        class Beep {
            gate[]  = {"bmkhs_dcBusOn"};
            rate[]  = {0.10, 0.10};         //{pitch, roll} trim travel per second
        };
    };

/////////////////////////////////////////////////////////////////////////////////////////////
// FMC              /////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Field reference: \bmkhs_helisim\fmc.hpp. PID gains {kp, ki, kd, limit}, the AH-64D's - retune.
//kp, ki, kd are HeliSim 1.6.2's scaled by old over new turn rate for this stick and these pedals: pitch x0.577,
//roll x0.551, yaw x0.642. The pitch and roll keys further down are scaled the same. Flown 2026-12-27.
//kp, ki, kd scaled for the 2026-12-10 refit's control power (guide step 9, fits/uh60.txt), from the 12-05
//gains: yaw x1.0996, roll x0.9333, pitch x1.0151.
//Every feature works through the pilot-assist servos on the No. 2 (utility) system, and the
//computer needs DC.
    class FMC {
        class Sas {
            gate[]      = {{"UTIL_HYD", 1260}, "bmkhs_dcBusOn"};
            pitch[]     = {0.002241, 0.0000, 0.00003016, 0.00};
            roll[]      = {0.00228, 0.0000, 0.00004693, 0.00};
            yaw[]       = {0.01562, 0.002615, 0.001323, 0.002523};
        };
        class AttitudeHold {
            gate[]      = {{"UTIL_HYD", 1260}, "bmkhs_dcBusOn"};
            subModes[]  = {"att"};
            alwaysOn    = 1;
            posPitch[]  = {0.03965, 0.003102, 0.03188, 0.1};  //FD HVR. 0.6x - it went unstable climbing at high power
            posRoll[]   = {0.0228, 0.004827, 0.03754, 0.1};
            attPitch[]  = {0.07969, 0.002154, 0.03877, 0.1};
            attRoll[]   = {0.05362, 0.002011, 0.02414, 0.1};
            trimGain[]  = {10, 10};         //deg per unit of beep trim
        };
        class AltitudeHold {
            gate[]      = {{"UTIL_HYD", 1260}, "bmkhs_dcBusOn"};
            rad[]       = {0.015, 0.00003, 0.0015, 0.05};
            bar[]       = {0.015, 0.006, 0.015, 0.15};
        };
        class HeadingHold {
            gate[]      = {{"UTIL_HYD", 1260}, "bmkhs_dcBusOn"};
            subModes[]  = {"hdg", "trn"};
            blendToKts  = 50;
            trnEnterBankDeg = 0;
            trnExit[]   = {2, 2, 2};
            hdg[]       = {0.2254, 0.06009, 0.01502, 0.1};
            trn[]       = {0.7512, 0.1802, 0.9011, 0.1};      //integral holds the pedal that centres the ball
        };
        //The FD panel: RALT, ALTP, ALT, IAS, HDG, FMS (nav) and HVR. Gains are a first cut - tune.
        class FlightDirector {
            gate[]        = {{"UTIL_HYD", 1260}, "bmkhs_dcBusOn"};
            modes[]       = {"ralt", "alt", "altp", "ias", "hdg", "nav", "hvr"};
            class Targets {               //{min, max, step, wraps}
                ralt[] = {0, 1000, 10};   //ft
                alt[]  = {0, 20000, 100}; //ft
                altp[] = {0, 20000, 100}; //ft
                ias[]  = {0, 200, 10};    //kt
                hdg[]  = {0, 360, 1, 1};  //deg
            };
            floorKts      = 50;           //KIAS
            hvrDecelKts   = 4;            //kt/s
            cycAuthority  = 0.8;
            vs[]          = {0.0002, 0.0001, 0.0000, 1.0};      //fpm; integral reaches full collective
            ias[]         = {0.5000, 0.0500, 0.0000, 5};      //kt to deg
            pitch[]       = {0.07969, 0.002154, 0.03877, 0.1};
            roll[]        = {0.05362, 0.002011, 0.02414, 0.03};    //integral trims out a standing bank
            yaw[]         = {0.2254, 0.06009, 0.01502, 0.1};
            hvrPitch[]    = {1.0000, 0.2000, 0.0000, 5};      //kt to deg
            hvrRoll[]     = {1.0000, 0.2000, 0.0000, 5};
        };
    };

    //Keyboard and mouse rate command: control per deg/s of rate error
    pidRateCommandPitch[] = {0.02583, 0.1292, 0.0002583, 1.0};
    pidRateCommandRoll[]  = {0.02012, 0.1006, 0.0002012, 1.0};
    //Yaw: a held key turns the nose at the same rate either way in the hover. A small ki closes the gap kp leaves: without it a
    //held key stuck at 33 of its 45 deg/s, flown 2026-12-27. The hover is centered, so both ways have the travel. Flown 2026-12-27.
    pidRateCommandYaw[]   = {0.0491, 0.025, 0.04067, 1.0};
    //Auto-pedal - the pilot's feet: the limit is the whole pedal (the hover is centered on the mixing, 140 kt takes 0.25 left). Aero: its
    //third value is pedal per deg/s of yaw rate, its limit keeps a full-power acceleration off the pedal stop
    pidAutoPedalHdg[]   = {0.03, 0.0064, 0.0481, 1.00};
    pidAutoPedalNtt[]   = {0.03274, 0.008184, 0.0491, 1.00};   //damped for a foot that moves 1 pedal/s: kd is 1.5 s of kp. Flown 2026-12-27
    pidAutoPedalAero[]  = {1.637, 4.91, 0.0491, 0.50};      //Flown 2026-12-27
    //Auto taxi: cyclic per kt of taxi speed error
    pidAutoTaxi[]       = {0.04433, 0.008872, 0.0000, 0.15};
    //Its roll, rolling on the wheels: cyclic per deg/s of roll rate, the limit the most cyclic
    pidAutoTaxiRoll[]   = {0.0000, 0.1341, 0.0000, 0.30};
