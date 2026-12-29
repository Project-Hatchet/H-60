// Countermeasure dispensing. Times from the AH-64D's HIDAS programs.
#define FLARE_LAUNCHERS ["hct_wpn_flareLauncher", "CMFlareLauncher"]
#define CHAFF_LAUNCHER "hct_wpn_chaffLauncher"

// The HH-60 has a second pair of flare buckets, up front
#define HAS_FRONT_BUCKETS(veh) (veh animationPhase "HH60Flares_show" > 0.5)

// A volley is one flare from every bucket, or one chaff. A key press is one volley.
#define CM_BUCKET_GAP 0.075 // s between a volley's buckets: together to the eye, but the launcher fires one at a time
#define CM_VOLLEY_GAP 0.45 // s from one volley to the next
#define CM_AUTO_VOLLEYS 3 // for one AUTO release
#define CM_AUTO_REACT_MIN 0.5 // s from a missile being declared to the AUTO release
#define CM_AUTO_REACT_MAX 0.9
#define CM_AUTO_HOLD 2.5 // s after an AUTO release before looking again

#define CMWS_RANGE 4000 // m
#define CMWS_MISS_DIST 150 // m, closest approach that makes a missile incoming
#define CMWS_MAX_TTG 15 // s to that approach
