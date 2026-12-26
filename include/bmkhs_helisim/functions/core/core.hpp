#ifndef BMKHS_HELISIM_CORE_HPP
#define BMKHS_HELISIM_CORE_HPP

#define STABILATOR_MODE_ALWAYSENABLED   2
#define STABILATOR_MODE_JOYSTICKONLY    1
#define STABILATOR_MODE_ALWAYSDISABLED  0

#define HOTAS                   0
#define KEYBOARD                1

//Seconds for the rotor brake to stop a rotor turning at 100%, and the Nr at or above which
//the system refuses to apply it at all.
#define ROTOR_BRAKE_STOP_SEC    45
#define ROTOR_BRAKE_MAX_NR      0.5

//The environment setting bmkhs_helisimEnvironment, in the order of fn_environmentWeather's table
#define ISA_STD                 0
#define EUROPE_SUMMER           1
#define EUROPE_WINTER           2
#define MIDDLE_EAST_SUMMER      3
#define MIDDLE_EAST_WINTER      4
#define CENTRAL_ASIA_SUMMER     5
#define CENTRAL_ASIA_WINTER     6
#define ASIA_SUMMER             7
#define ASIA_WINTER             8

#define MIN_TIME_BETWEEN_UPDATES 0.3

#define EPSILON                 0.000001
#define MIN_THRUST              1
#define FEET_TO_METERS          0.3048
#define METERS_TO_FEET          3.28084
#define KG_TO_LBS               2.20462
#define MPS_TO_KNOTS            1.94384
#define MPS_TO_FPM              196.85
#define FPM_TO_MPS              0.00508
#define KNOTS_TO_MPS            0.51444
#define RAD_TO_DEG              57.29578

#define GRAVITY                 9.806
#define DEG_C_TO_KELVIN         273.15

//The standard atmosphere (U.S. Standard Atmosphere 1976), which pressure altitude is read against
#define ISA_PRESSURE_HPA        1013.25
#define ISA_TEMP_K              288.15
#define ISA_LAPSE               0.0065  //K per m - 1.98 C per 1,000 ft
#define ISA_EXPONENT            5.25588
#define DRY_ADIABATIC_LAPSE     0.0098  //K per m - 3 C per 1,000 ft, the afternoon's air above the ground
#define GAS_CONSTANT_DRY_AIR    287.05  //J/kg K
#define VAPOUR_DENSITY_DEFICIT  0.378   //the share of its own pressure by which vapour lightens the air
#define VAPOUR_MASS_RATIO       0.622   //water vapour's molar mass over dry air's
#define LATENT_HEAT_VAPOUR      2.5e6   //J/kg, taken from the air by the water it evaporates
#define SPECIFIC_HEAT_AIR       1004.0  //J/kg K

//The environment's day. fn_environmentWeather solves the clock and the sky once every WEATHER_PERIOD.
//Arma's overcast is read as middle cloud: the share of sunlight a full cover stops by day and of the
//ground's heat it keeps in by night (Stull, Practical Meteorology, eq. 2.35 and 2.39).
#define ENV_WEATHER_PERIOD      1.0     //s
#define ENV_CLOUD_DAY           0.7
#define ENV_CLOUD_NIGHT         0.3
//The night's cold layer above the ground (Stull 18.4): its constant, and the least wind it is solved for
#define ENV_NIGHT_LAYER_A       0.15    //m^1/4 s^1/4
#define ENV_NIGHT_WIND_MIN      1.0     //m/s
#define ENV_FOG_TOP             91.44   //m - 300 ft above the ground, the top of full fog
//Rain. The mission's rain, 0..1, is three even bands - light, moderate and heavy - smooth through their
//edges: the AMS Glossary's limits for light and moderate, and the rate at full rain.
#define ENV_RAIN_LIGHT          2.5     //mm/h - 0.10 in/h, the top of light rain
#define ENV_RAIN_MODERATE       7.6     //mm/h - 0.30 in/h, the top of moderate rain
#define ENV_RAIN_TOP            50.0    //mm/h at full rain
#define ENV_RAIN_RECOVERY       1800.0  //s - rain-cooled air mixes back out to within 5% in 1.5 h
//Height above ground and the mission's wind are eased, so a cliff edge or a jump in the wind is a drift
#define ENV_AGL_TIME            3.0     //s
#define ENV_WIND_TIME           5.0     //s
//Gusts (MIL-F-8785C). Metres and metres per second, because the flight model works in metres - the feet
//and knots are what the specification gives them in.
#define GUST_HEIGHT_MIN         3.048   //10 ft - its height functions stop here
#define GUST_LOW_TOP            304.8   //1,000 ft - below it the gusts' strength is the wind's
#define GUST_HIGH_BASE          609.6   //2,000 ft - above it their strength is its table's
#define GUST_HIGH_SIZE          533.4   //1,750 ft - a gust's size above it
#define GUST_WIND_STEP          7.717   //15 kt - the wind between its table's none, light, moderate and severe
#define GUST_AIRSPEED_MIN       1.0     //m/s - a gust is crossed no slower than this

#define VEL_ETL                 12.347
#define VEL_VBE                 38.583  //75 kts
#define VEL_VNE                 128.611 //250 kts
#define VEL_VRS                 24.384
#define ROTOR_WEIGHT_LIFT_LOSS  0.40    //lift lost per unit of gross weight over the rotor tables' fitted weight
#define ROTOR_WEIGHT_LIFT_GAIN  0.80    //lift gained per unit of gross weight under it
#define ISA_STD_DAY_AIR_DENSITY 1.225

#define VRS_SCALAR_EXPONENT     0.3

//Vortex ring state warning bands. Metres per second of descent, because the flight model
//works in metres - the feet per minute are what they were specified in. VEL_VRS is the
//fourth band, fully developed.
#define VRS_BAND_ENTERING       10.160  //2000 fpm
#define VRS_BAND_DEVELOPING     14.897  //2933 fpm
#define VRS_BAND_IMMINENT       19.634  //3867 fpm
//Advance ratio ceiling - the 4.65*mu^2 profile growth diverges past here
#define MU_MAX                  0.35

//FMC hold switch speeds, breakouts and authorities are the aircraft's - class FMC, fmc.hpp

#define CENTER_TRIM_VAL               0.05
#define BETA_G_TAU                    0.60

//Keyboard auto-attitude (CASUAL only - gated purely on bmkhs_helisimRealismSetting; it is
//intrinsic to the casual flight model, not an independently switchable option).
//The keyboard has no proportional axis - a key is fully down or fully up - so a keyboard
//player cannot command an ATTITUDE, only a direction. These assists convert that on/off
//key into a RATE command that integrates a moving attitude TARGET, which a PID then flies
//the airframe to. Holding a key sweeps the target smoothly; releasing simply stops the
//sweep. There is no tap-vs-hold fork and no capture EVENT anywhere - the target is a
//continuous function of key state, so the resulting force-trim is continuous too (the old
//0.15s tap/hold branch snapped the target on release, which is what made it feel notchy).
//
//PITCH and ROLL are deliberately ASYMMETRIC because the two axes mean different things:
//  PITCH target PERSISTS on release. In this force model pitch attitude IS airspeed
//    selection - progressive forward cyclic is the only path to the full speed envelope
//    (NOE 20-40kt, max endurance, max range, Vne). Decaying pitch to level would peg a
//    keyboard player at the single airspeed that wings-level happens to trim to (~90kt).
//  ROLL target DECAYS to wings-level on release. A standing bank carries no information
//    the player wants to keep, and the airframe has a persistent right-roll trim offset
//    (CCW rotor + thrusting tail) that a rate-damping SAS cannot null - SAS has a ZERO
//    setpoint on RATE, so once the rate bleeds off it holds whatever bank it is in. The
//    decay-to-level target plus the PID integrator is what actually removes that offset.
#define AUTO_ATT_PITCH_RATE           6.0     //deg/s of target sweep at full pitch key
#define AUTO_ATT_ROLL_RATE            25.0    //deg/s of target sweep at full roll key
#define AUTO_ATT_ROLL_LEVEL_RATE      20.0    //deg/s the roll target decays back to level
#define AUTO_ATT_KEY_DEADBAND         0.10    //below this the key counts as released
//NOTE: the old AUTO_ATT_TRIM_RATE (a plain lerp into force-trim) is gone - the PILOT HANDS model
//below replaced it, giving the same smoothing plus a rate limit and a proper breakout re-seed.
//If the loop oscillates, lower the PID kp rather than slowing the hands down: a slow output stage
//hides gain problems instead of fixing them, and reintroduces the phase lag that caused the
//original wobble.

//ENVELOPE LIMITS. The keyboard player's technique is to MASH the key: the target sweeps to the
//limit and STAYS there, so the limit is not a safety net, it IS the commanded attitude in normal
//use. That makes the limit values the primary handling knob for keyboard flying.
//
//Two envelopes, selected by the STICKY CONTROL INTERRUPT key (bmkhs_kbStickyInterupt -
//already a hold-type action: true on keydown, false on keyup). Held = EXPANDED. Reusing it keeps
//the "override the automatics" idea in one place instead of adding another bind.
//
//ROLL is limited by TURN RATE, not by a flat bank angle, because the bank needed for a given turn
//rate scales with speed: bank = atan(V * omega / g). A flat limit makes the same key press a tight
//turn when slow and a lazy one when fast; a rate limit gives consistent turn PERFORMANCE across
//the envelope, which is what "mash the key and it turns" should mean. The flat cap still applies
//on top so the bank cannot run away at high speed.
//PITCH is ASYMMETRIC and SCHEDULED, because nose-down authority has to be EARNED with height and
//speed while nose-up never can hurt you (there is no terrain above the aircraft). This is what
//gives a keyboard player - or Preston - a sane ACCELERATION PROFILE out of a hover instead of the
//ability to plant the chin bubble in the dirt by mashing forward at 3 feet:
//
//  NOSE UP   : flat 15 deg, expanded 30. No gates.
//  NOSE DOWN : 5 deg within 5ft AGL, scheduled up to 10 deg with AIRSPEED while still below 50ft,
//              then 15 deg once above 50ft. Expanded 30 deg - the override DOES bypass the gates
//              (deliberate: if the pilot holds override at 3 feet and dives it in, that is on them).
#define AUTO_ATT_PITCH_UP_LIMIT       15.0    //deg, normal   nose-UP clamp
#define AUTO_ATT_PITCH_DN_LIMIT_GND   5.0     //deg, nose-DOWN clamp within GND_AGL of the ground
#define AUTO_ATT_PITCH_DN_LIMIT_LOW   10.0    //deg, nose-DOWN clamp low but at speed (below 50ft)
#define AUTO_ATT_PITCH_DN_LIMIT_HI    15.0    //deg, nose-DOWN clamp above 50ft
#define AUTO_ATT_PITCH_LIMIT_EXP      30.0    //deg, expanded clamp, BOTH directions (override)
#define AUTO_ATT_PITCH_GND_AGL        5.0     //ft AGL, at/below this the ground clamp applies
#define AUTO_ATT_PITCH_DN_SPD_LO      2.572   //  5kt GS, start of the nose-down speed schedule
#define AUTO_ATT_PITCH_DN_SPD_HI      25.722  // 50kt GS, end of the nose-down speed schedule
#define AUTO_ATT_ROLL_LIMIT           30.0    //deg, normal   hard bank cap (rate limit binds first)
#define AUTO_ATT_ROLL_LIMIT_EXP       60.0    //deg, expanded hard bank cap
#define AUTO_ATT_TURN_RATE            3.0     //deg/s, standard rate turn (normal envelope)
#define AUTO_ATT_TURN_RATE_EXP        6.0     //deg/s, double standard rate (expanded envelope)
#define AUTO_ATT_TURN_MIN_BANK        5.0     //deg, floor on the rate-derived bank so a near-hover
                                              //     still has some roll authority (V->0 => bank->0)

//THREE REGIMES, mirroring the auto-pedal's three. Auto-attitude IS the pilot's hands on the cyclic
//(the auto-pedal is their feet) - and specifically a MACHINE pilot: perfect, tireless, and with no
//use for the FMC hold modes. The holds are REALISTIC-ONLY, for the human pilot who does tire; auto-
//attitude neither drives them nor defers to them, it simply flies. What the hands are TRYING to
//achieve changes with flight phase, because a hand that only knows how to hold an attitude cannot
//hold a hover:
//
//  POS (hover, < 5kt)      -> both axes hold POSITION over the ground. Attitude is not a goal here,
//                             it is a RESULT: pitch and bank can never be exactly zero because the
//                             aircraft settles wherever the forces balance (tail thrust, CG, wind).
//                             The loop nulls ground velocity and an integrator finds the STANDING
//                             cyclic offset that cancels those forces - exactly what a real pilot's
//                             hand does. Keys command a reposition VELOCITY; release re-captures the
//                             datum where the aircraft now is.
//
//  VEL (transition)        -> ROLL nulls LATERAL ground velocity; PITCH holds FORWARD velocity.
//                             Roll is the critical one: the pedals are holding NOSE-TO-TAIL trim in
//                             this regime (velocity vector on the nose), so any lateral drift makes
//                             the pedals chase a sideways velocity vector and the two loops fight
//                             each other. The hands must kill the drift with bank so the feet have
//                             something sane to trim to.
//
//  ATT (cruise)            -> both axes hold the swept PITCH/ROLL target. Only reached when the
//                             aircraft is genuinely in cruise.
//
//GATE: the ATT regime requires BOTH fast AND high - the same LOW-OR-SLOW rule the auto-pedal uses
//for aerodynamic trim. Below 50kt **OR** below 50ft the aircraft is still in the velocity world:
//NOE flight can sit well above 50ft while masked and is still nose-to-tail, and a fast run down low
//is likewise. Both gates must clear before attitude becomes the thing being held.
//
//All boundaries are BLENDED by weight, never switched, so the cyclic cannot step at a handover.
//Every regime's PID runs only while it carries weight (a PID whose output is multiplied by zero
//must not integrate, or it winds up against an error it is not allowed to correct and the windup
//leaks into the trim when the weight comes back). Each regime keeps its own gains: the error units
//differ (m/s of ground velocity vs degrees of attitude) and the numbers are not comparable.
#define AUTO_ATT_POS_SPD_LO           2.572   //  5kt GS - fully POS (position hold) below this
#define AUTO_ATT_POS_SPD_HI           7.717   // 15kt GS - fully out of POS above this
#define AUTO_ATT_ATT_SPD_LO           23.150  // 45kt GS - start of the VEL->ATT speed gate
#define AUTO_ATT_ATT_SPD_HI           28.290  // 55kt GS - fully fast enough for ATT above this
#define AUTO_ATT_ATT_AGL_LO           40.0    //ft AGL  - start of the VEL->ATT height gate
#define AUTO_ATT_ATT_AGL_HI           60.0    //ft AGL  - fully high enough for ATT above this
#define AUTO_ATT_HOVER_VEL_RATE       2.5     //m/s of commanded ground velocity at full cyclic key
#define AUTO_ATT_HOVER_VEL_LIMIT      5.0     //m/s cap on that commanded reposition velocity
#define AUTO_ATT_VEL_ACCEL_RATE       4.0     //m/s per second of commanded FORWARD velocity sweep
#define AUTO_ATT_VEL_CMD_LIMIT        30.0    //m/s cap on commanded forward velocity (~58kt, past
                                              //     which the ATT regime has taken over anyway)

//PILOT HANDS MODEL - the cyclic equivalent of the auto-pedal's PILOT FEET model, and it exists for
//the same reason: the machine pilot stands in for a human, and a human does not apply a fresh PID
//solution 60 times a second. Two limits model that, applied to the BLENDED regime output so a
//regime handover is smoothed too:
//  RATE - maximum cyclic travel per second. A hand cannot step from one stick position to another
//         instantly. Faster than the feet (0.35): hands are quicker and more precise than legs.
//  TAU  - first-order lag time constant (s). Rolls off high-frequency PID content. Shorter than the
//         feet (0.45) for the same reason.
//ORDER MATTERS - lag FIRST, then rate-limit the lagged result (see the auto-pedal note; limiting
//first converges to a fraction of the commanded value and gets worse at higher frame rates).
//On BREAKOUT the filter state is re-seeded to where the stick actually is, so when the pilot lets
//go the machine pilot picks up from that position instead of rate-limiting back from a stale one.
#define AUTO_ATT_CYCLIC_RATE          1.200   //full cyclic sweep in ~0.8s
#define AUTO_ATT_CYCLIC_TAU           0.150   //s, first-order lag on the hands
//Position-recovery integral: biases the VELOCITY SETPOINT toward the datum, so the loop does not
//merely stop the drift, it flies back to where it started.
//POSITION RECOVERY -> velocity setpoint. This converts "how far off datum am I" into "how fast
//should I fly back", and the velocity loop then chases that setpoint.
//
//It is now PROPORTIONAL (metres of error -> m/s of return), not an accumulating integral. The
//integral form saturated: measured in a real hover it sat pinned at its clamp (int 0.300 = the
//ki_clamp, setpoint 0.400 = the ICLAMP) while the aircraft drifted aft at 4.7 m/s. The loop was
//asking to return at 0.4 m/s against a drift ten times faster, so the position error grew without
//bound, the integral could never unwind, and it read as "the cyclic never puts in enough" - it
//genuinely wasn't asking for enough. A proportional term cannot saturate like that: the further
//off the datum, the faster the commanded return, all the way up to the cap.
//
//PKP: m/s of return per metre of error. 0.5 = 1 m off datum -> come back at 0.5 m/s.
//PCLAMP: ceiling on the commanded return speed. Must be comfortably above normal drift rates or
//it re-creates the same saturation; 4.0 m/s is a brisk reposition, not a lunge.
//If it OVERSHOOTS the datum and oscillates, lower PKP (it is chasing too hard). If it drifts and
//never comes back, raise PKP. The velocity PID gains are a separate concern - tune this first.
//PCLAMP measured too hot at 4.0: combined with the velocity loop's gains it drove the cyclic
//output to full deflection (out R/P both 1.000) and oscillated violently. A real pilot recovering
//drift does not ask for 4 m/s of return - keep the commanded return modest and let the loop
//converge, rather than demanding a fast recovery the airframe can only chase with full stick.
//NOTE: `HOV set` sitting exactly on PCLAMP is NOT automatically a problem to fix. In a hover that
//has drifted off datum, wanting maximum return velocity is the correct answer - the cap is doing
//its job. Raising it to 2.5 alongside a lead increase made the aircraft much worse. Change this
//only in isolation, and only if the aircraft cannot recover position at all.
#define AUTO_ATT_HOVER_POS_PKP        0.3000  //m/s of return velocity per metre of position error
#define AUTO_ATT_HOVER_POS_PCLAMP     1.5000  //m/s ceiling on the commanded return velocity
//Fraction of the CURRENT cyclic trim seeded into the hover integrators on regime entry, to avoid
//the wind-up-from-zero transient (see the seed block in fn_getInput). Deliberately well under 1.0:
//the settled trim is kp*error + ki*integral, so seeding the FULL trim as integral over-seeds it
//and the loop stacks its kp term on top - measured as the integral railing and near-full forward
//cyclic. This puts the integral in the right neighbourhood and lets it converge the rest.
#define AUTO_ATT_HOVER_SEED_FRAC      0.4000  //share of current trim seeded into the integral

//DIRECT INTEGRAL SEED - the trim-fraction seed above is only a fallback for the first entry of a
//session (when no settled value is known yet). Once the loop has held a steady hover, the value
//its integral CONVERGED TO is a far better seed than any fraction guessed off the trim, so that
//converged value is remembered and re-seeded on the next entry.
//
//Why this matters: measured, the pitch integral settles PINNED at its 0.55 clamp, but the
//trim-fraction seed only lands around 0.35 - so on every entry the loop still had ~0.2 of integral
//to climb while the aircraft was already drifting, and that climb is what oscillated (2.5 cycles
//before it caught up). Seeding the converged value removes the climb entirely.
//
//"Settled" = the loop is holding station: drift under SEED_LEARN_VEL on both axes. Only then is
//the integral a trustworthy representation of the standing hover offset.
#define AUTO_ATT_HOVER_SEED_LEARN_VEL 0.2500  //m/s - below this on both axes, the hover is settled
                                              //      and its integral is worth remembering

//ACCELERATION LEAD - what makes the machine pilot ANTICIPATE instead of chase.
//
//A velocity-error loop is inherently reactive: it cannot act until the aircraft is ALREADY
//moving, so it is forever correcting a drift that has happened. A real pilot does not fly that
//way - they feel the aircraft START to go and lead with cyclic before any drift exists, which
//is why hand-flying a hover works at all.
//
//The PID's kd term is a poor substitute: it differentiates the VELOCITY ERROR, which is the same
//lagging signal, and it is noisy. This instead feeds the airframe's own measured ACCELERATION
//(bmkhs_accelX/Y - the smoothed derivative of the very velocity the loop nulls, so it is
//already in the same frame and needs no sign conversion) as a SEPARATE lead term. Cyclic goes in
//as the aircraft begins to accelerate, not after it has built speed.
//
//Sign: acceleration ADDS to the velocity error in the same sense - "moving right AND accelerating
//right" needs more correction than "moving right but already slowing". Effectively this makes the
//loop act on a short-horizon PREDICTION of velocity (vel + accel*horizon) rather than on velocity
//alone. KLEAD is that horizon in seconds: 0.35 = "correct for where it will be in a third of a
//second". Too large and it over-anticipates and hunts; too small and it reverts to reactive.
//TUNING HISTORY - 0.35 is the best value found so far, do not raise it without testing:
//  0.35 - measurably good. Lateral drift nearly killed (0.195 m/s), output well clear of the
//         rails (0.106/0.220), no oscillation.
//  0.60 - MUCH worse. Over-anticipation: the loop acts on predicted motion far enough ahead that
//         its own correction becomes the next frame's acceleration, so it drives itself. The
//         lead term is positive feedback if the horizon exceeds the loop's response time.
#define AUTO_ATT_ACCEL_LEAD           0.3500  //s, prediction horizon on measured acceleration
#define AUTO_ATT_ACCEL_LEAD_CLAMP     2.0000  //m/s cap on the lead contribution (keeps a noisy
                                              //     accel spike from railing the command)
#define AUTO_ATT_HOVER_POS_DEADBAND   0.30    //m, position error ignored inside this (no hunting)

//Auto-pedal aero gate: ball centred only when high AND fast; nose-to-tail when low OR slow.
//Hand-offs are seamless - the incoming loop starts from the pedal the foot holds.
#define AUTOPEDAL_AERO_IN_FT          50.0    //ft AGL - aero above this AND AERO_IN_KTS
#define AUTOPEDAL_AERO_IN_KTS         50.0    //kt ground speed
#define AUTOPEDAL_AERO_OUT_FT         45.0    //ft AGL - back to nose-to-tail below this OR AERO_OUT_KTS
#define AUTOPEDAL_AERO_OUT_KTS        45.0    //kt ground speed

//Auto-pedal deadbands - error inside is ignored (a pilot accepts a small standing skid); the band
//is subtracted outside it so the response has no step at the edge. The slip channels only: a held
//heading has no band, in the hover or on the wheels.
#define AUTOPEDAL_AERO_DEADBAND_G     0.004
#define AUTOPEDAL_NTT_DEADBAND_DEG    0.750
//Forward speed at which the pedals hand over from heading hold to nose-to-tail trim
#define AUTOPEDAL_NTT_SPD             5.144   //10kt forward
//The foot moves like a pilot's: brisk for a nudge, faster the further it has to go, a full stroke
//in about a second. Its speed is FOOT_RATE_PER x the pedal still to go, never below FOOT_RATE_MIN
//nor above FOOT_RATE_MAX, and it stops on the pedal - no overshoot. Fitted to measured pedal work
//(2026-11-10 flight log): 0.08 of pedal in 0.24 s, 0.3 in 0.47 s, 0.48 in 0.65 s. The pilot's
//key rides the same foot - a key is 0 or 1, and it is the foot that makes a stroke of it.
#define AUTOPEDAL_FOOT_RATE_MIN       0.2     //pedal/s - a nudge
#define AUTOPEDAL_FOOT_RATE_PER       8.0     //pedal/s per unit of pedal still to go
#define AUTOPEDAL_FOOT_RATE_MAX       1.0     //pedal/s - a full stroke
#define AUTOPEDAL_FEEL               0.01    //pedal per deg/s of yaw left - foot settles where the yaw stops
#define AUTOPEDAL_FOOT_ARRIVED        0.01    //foot this close to the pedal it eases to is on it
#define AUTOPEDAL_HDG_SETTLE_DPS      2.0     //deg/s - under it the yaw has stopped
//A pedal key's tap in the hover moves the heading held; down longer than TAP_TIME it is a turn
#define AUTOPEDAL_TAP_DEG             1.0     //deg
#define AUTOPEDAL_TAP_TIME            0.25    //s

//Auto-pedal on the wheels (TAXI, by the squat switch), on the air's loops: the heading held under NTT_SPD,
//the nose on the direction of travel above it. A held pedal asks one steady rate, the pack's autoPedalTaxiRate,
//no tap; held through lift-off it blends into the air's by AUTOTAXI_BLEND_FT. FOOT_GAIN goes by weight on wheels, the value at static load to
//the air's as the squat strut unloads: the pedal turns the UH-60 107 deg/s2 per pedal in the hover, 37 on its
//wheels, with no yaw damping there (2026-12-11 flight logs).
//The heading held is the one a released turn stops on: the foot on the pedal it eases to AND the yaw
//stopped, where the hover takes either.
#define AUTOPEDAL_TAXI_FOOT_GAIN      3.0     //the foot's loops, ease and pace at static load, times the air's
#define AUTOPEDAL_TAXI_SPD            1.0     //m/s ground speed - below it the aircraft is stopped
#define AUTOPEDAL_TAXI_STOP_TIME      2.0     //s after release - a turn still going is held where it is

//The aircraft flies on velocities and body rates as the engine gives them. The copies a display
//reads (bmkhs_vel*Filtered) and the accelerations are smoothed over a time, the same at any frame rate.
#define VEL_SMOOTH_TIME               0.15    //s
#define ACCEL_SMOOTH_TIME             0.20    //s

//Core's rigid body (useCoreRigidBody): after touching anything in flight Arma's physics has the aircraft this long
#define RIGID_BODY_CONTACT_TIME       1.0     //s
//Its limits, set above what an aircraft is fitted to reach: a runaway stops at them
#define RIGID_BODY_RATE_MAX_PITCH     240.0   //deg/s
#define RIGID_BODY_RATE_MAX_ROLL      240.0   //deg/s
#define RIGID_BODY_RATE_MAX_YAW       240.0    //deg/s
#define RIGID_BODY_SPEED_MAX          128.6   //m/s, 250 kt - the rotor and drag tables stop at 180 kt
//A control's hand-off (inputScheme): the travel, of -1..1, a stick, pedal, lever or mouse has to move from where it rested to take
//its axis from the keys or auto pedal
#define INPUT_TAKE_TRAVEL             0.01
//RATE COMMAND, keyboard and mouse cyclic, and the pedal under auto pedal. The control commands a rate and
//releasing it holds the attitude. It is driven from the error between the commanded rate and the measured body rate.
//The rates are the pack's rateCommandPitch[] / Roll[] / Yaw[].
#define RATECMD_TAP_TIME              0.15    //s - a key down no longer than this is a tap
#define RATECMD_EASE_YAW              30.0    //deg/s2 - in the hover a held pedal's rate builds from nothing at this, a pilot easing in
#define RATECMD_DEADBAND              0.02    //control travel below this is released
#define RATECMD_HOLD_GAIN             2.0     //deg/s commanded per deg off the held attitude
#define RATECMD_COAST                 0.2     //s of the rate at release added to the held attitude
#define RATECMD_TRIM_RATE             1.0     //deg/s - below this, commanded and measured, the aircraft is settled
#define RATECMD_TRIM_TIME             0.5     //s settled before the stick's position becomes the trim

//AUTO TAXI, the keyboard's pitch on the wheels. Under the takeoff torque a pitch key is a taxi speed the
//cyclic holds; over it the forward key holds the pack's autoTaxiPitchFloor on the rate command's pitch loop.
//Gains are the pack's pidAutoTaxi[].
#define AUTOTAXI_SPD                  3.087   //m/s - 6 kt, forward or backward
#define AUTOTAXI_TQ_TAKEOFF           0.40    //highest engine torque at which the aircraft is taking off
#define AUTOTAXI_TQ_TAXI              0.35    //and back under which it is taxiing again
#define AUTOTAXI_CYCLIC_MAX           0.30    //most cyclic the taxi speed is held with
#define AUTOTAXI_HAND_TIME            0.25    //s - the hand moves the cyclic over this, but for the takeoff hold's loop
#define AUTOTAXI_BLEND_FT             50.0    //ft AGL - by here a rolling takeoff's forward key, and a pedal held through lift-off, is all the air's rate

//TRIM SOLVE, an aircraft placed running in the air: Newton's method on the collective and the cyclic and pedal trim
#define TRIM_SOLVE_ITERATIONS         10      //most steps it takes
#define TRIM_SOLVE_DELTA              0.001   //control travel a control is moved to find its effect
#define TRIM_SOLVE_STEP_MAX           0.15    //most control travel one step moves a control
#define TRIM_SOLVE_DONE               0.0001  //control travel - the largest move of a step under this is trimmed
#define TRIM_SOLVE_LIFT_TOL           0.001   //of the weight - lift this close to it holds the aircraft up
#define TRIM_SOLVE_BISECTIONS         14      //halvings to find the collective at the torque limit
#define TRIM_SEED_KTS_STEP            5.0     //kt - too heavy to hold level, the airspeed is raised by this until it can
#define TRIM_SEED_KTS_MAX             80.0    //kt - and no further than this

//An aircraft spawned in the air with nobody aboard goes on the ground (bmkhs_fnc_corePlaceEmpty)
#define PLACE_EMPTY_WAIT              1.0     //s - held where it spawned this long, for a script to put a crew in
#define PLACE_EMPTY_HEIGHT            0.5     //m - above the surface under it by more than this is in the air
#define PLACE_EMPTY_RANGE             5000.0  //m - how far below it a roof or a deck is looked for

//Force-vector debug drawing. This was previously #ifdef __A3_DEBUG__, which is dead
//code under HEMTT - that macro is hardcoded to 0 in a lookup the #ifdef existence
//check never consults, so every block was compiled out unconditionally and the
//debug graphics could never draw. Gate on the CBA setting instead so it is
//togglable at runtime.
#define BMKHS_FM_DEBUG (!isNil "bmkhs_fmDebug" && {bmkhs_fmDebug})

//The forces readout is its own switch, so the window can be had without the hint
//and the 3D debug graphics that BMKHS_FM_DEBUG brings with it. Every force
//generator tests this before publishing its row. The flight log reads the rows too.
#define BMKHS_FORCES_DEBUG ((!isNil "bmkhs_forcesDebug" && {bmkhs_forcesDebug}) || {!isNil "bmkhs_flightLog" && {bmkhs_flightLog}})

#endif
