/////////////////////////////////////////////////////////////////////////////////////////////
// Flight Controls //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
    inputLagValue     = 0.95;
    //Auto taxi pitch floor
    autoTaxiPitchFloor = -3.0;    //deg

/////////////////////////////////////////////////////////////////////////////////////////////
// Control Mixing ///////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
    //Each mix adds control travel to one rotor axis, from one control's position.
    //  source     - "collective" (0..1) or "pedal" (-1..1, + right)
    //  target     - "pitch" (+ fwd), "roll" (+ left) or "yaw" (+ right pedal)
    //  table[]    - {{source position, added travel}, ...}
    //  gate[]     - optional, all must hold - same form as component gates. No gate:
    //               mechanical, always applied.
    //  airspeed[] - optional, {{knots, scale}, ...}
    //From the rig (python/dev/forces.py) at 80 pct of full compensation, so the pilot still
    //holds left pedal with power. YawToPitch reads the tail rotor command (pedal plus the
    //collective yaw mixes). CollectiveToPitch is the rig's leftover - Core has no stabilator downwash.
    //CollectiveAirspeedToYaw is not rig-derived yet.
    class ControlMixing {
        //Mixing unit. Fwd cyclic as collective increases. On the aircraft it cancels rotor
        //downwash on the stabilator, which HeliSim does not model - so this is only the rig's
        //leftover main rotor / CG pitch at 80 pct.
        class CollectiveToPitch {
            source  = "collective";
            target  = "pitch";
            table[] = {
                { 0.0,  0.000},
                { 0.1, -0.001},
                { 0.2, -0.001},
                { 0.3, -0.002},
                { 0.4, -0.003},
                { 0.5, -0.003},
                { 0.6, -0.004},
                { 0.7, -0.004},
                { 0.8, -0.005},
                { 0.9, -0.004},
                { 1.0,  0.001}
            };
        };
        //Mixing unit. More tail rotor pitch (left pedal) as collective increases - torque
        class CollectiveToYaw {
            source  = "collective";
            target  = "yaw";
            table[] = {
                { 0.0,  0.000},
                { 0.1, -0.007},
                { 0.2, -0.014},
                { 0.3, -0.021},
                { 0.4, -0.028},
                { 0.5, -0.035},
                { 0.6, -0.042},
                { 0.7, -0.052},
                { 0.8, -0.062},
                { 0.9, -0.092},
                { 1.0, -0.194}
            };
        };
        //Mixing unit. Left cyclic as collective increases - tail rotor rolling moment and
        //translating tendency
        class CollectiveToRoll {
            source  = "collective";
            target  = "roll";
            table[] = {
                { 0.0,  0.000},
                { 0.1,  0.001},
                { 0.2,  0.001},
                { 0.3,  0.002},
                { 0.4,  0.002},
                { 0.5,  0.002},
                { 0.6,  0.003},
                { 0.7,  0.003},
                { 0.8,  0.002},
                { 0.9, -0.001},
                { 1.0, -0.019}
            };
        };
        //Mixing unit. Aft cyclic as tail rotor pitch increases (left pedal) - canted tail
        //rotor lift
        class YawToPitch {
            source  = "pedal";
            target  = "pitch";
            table[] = {
                {-1.0, -0.173},
                {-0.8, -0.157},
                {-0.6, -0.126},
                {-0.4, -0.084},
                {-0.2, -0.037},
                { 0.0,  0.000},
                { 0.2,  0.037},
                { 0.4,  0.069},
                { 0.6,  0.093},
                { 0.8,  0.109},
                { 1.0,  0.120}
            };
        };
        //Left cyclic as tail rotor pitch increases (left pedal) - tail rotor side thrust above the CG.
        //Rig x0.25 - full rig rolled it over.
        class YawToRoll {
            source  = "pedal";
            target  = "roll";
            table[] = {
                {-1.0,  0.063},
                {-0.8,  0.057},
                {-0.6,  0.046},
                {-0.4,  0.030},
                {-0.2,  0.014},
                { 0.0,  0.000},
                { 0.2, -0.014},
                { 0.4, -0.026},
                { 0.6, -0.034},
                { 0.8, -0.040},
                { 1.0, -0.044}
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
//Every feature works through the pilot-assist servos on the No. 2 (utility) system, and the
//computer needs DC.
    class FMC {
        class Sas {
            gate[]      = {{"UTIL_HYD", 1260}, "bmkhs_dcBusOn"};
            pitch[]     = {0.0026, 0.0000, 0.000035, 0.00};
            roll[]      = {0.0017, 0.0000, 0.000035, 0.00};
            yaw[]       = {0.0156, 0.00261, 0.00132, 0.002523};
        };
        class AttitudeHold {
            gate[]      = {{"UTIL_HYD", 1260}, "bmkhs_dcBusOn"};
            subModes[]  = {"att", "spd"};
            alwaysOn    = 1;
            spdAboveKts = 50;
            posPitch[]  = {0.046, 0.0036, 0.037, 0.1};     //FD HVR. 0.6x - it went unstable climbing at high power
            posRoll[]   = {0.017, 0.0036, 0.028, 0.1};
            attPitch[]  = {0.0925, 0.0025, 0.0450, 0.1};
            attRoll[]   = {0.0400, 0.0015, 0.0180, 0.1};
            spdPitch[]  = {0.5000, 0.0500, 0.0000, 10};      //airspeed hold - retune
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
            hdg[]       = {0.2250, 0.0600, 0.0150, 0.1};
            trn[]       = {0.7500, 0.1800, 0.9000, 0.1};      //integral holds the pedal that centres the ball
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
            pitch[]       = {0.0925, 0.0025,  0.0450, 0.1};
            roll[]        = {0.0400, 0.0015,  0.0180, 0.03};    //integral trims out a standing bank
            yaw[]         = {0.2250, 0.0600,  0.0150, 0.1};
            hvrPitch[]    = {1.0000, 0.2000, 0.0000, 5};      //kt to deg
            hvrRoll[]     = {1.0000, 0.2000, 0.0000, 5};
        };
    };

    //Keyboard and mouse rate command: control per deg/s of rate error
    pidRateCommandPitch[] = {0.0300, 0.1500, 0.00030, 1.0};
    pidRateCommandRoll[]  = {0.0150, 0.0750, 0.00015, 1.0};
    pidRateCommandYaw[]   = {0.0800, 0.2000, 0.00080, 1.0};
    //Auto-pedal - the pilot's feet: the limit is the whole pedal (the hover alone takes 0.41 left). Aero: its
    //third value is pedal per deg/s of yaw rate, its limit keeps a full-power acceleration off the pedal stop
    pidAutoPedalHdg[]   = {0.0400, 0.0080, 0.0400, 1.00};
    pidAutoPedalNtt[]   = {0.0600, 0.0320, 0.0400, 1.00};   //kp half the AH-64D's - hitched into NTT
    pidAutoPedalAero[]  = {2.4000, 8.0000, 0.0300, 0.50};
    pidAutoPedalTaxi[]  = {0.0400, 0.0080, 0.0080, 1.00};
    //Heading hold on the wheels under 10 kt: pedal per deg of heading error
    pidAutoPedalTaxiHdg[] = {0.2000, 0.1200, 0.0400, 1.00};
    //Auto taxi: cyclic per kt of taxi speed error
    pidAutoTaxi[]       = {0.05144, 0.01029, 0.0000, 0.15};
    //Its roll, rolling on the wheels: cyclic per deg/s of roll rate, the limit the most cyclic
    pidAutoTaxiRoll[]   = {0.0000, 0.1000, 0.0000, 0.30};
