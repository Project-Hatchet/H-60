// Constants of the flechette rocket scripts, from the AH-64D (fza_ah64_controls systemConstants.h).
// How far back and forward along its path a rocket is moved to burst at its distance (m)
#define HYDRA_FUZE_BACK    150
#define HYDRA_FUZE_FORWARD 40
// Bursts sent together (s, m), people worked out a frame, bursts traced to each, hits at most
#define HYDRA_FRAG_BATCH_TIME 0.25
#define HYDRA_FRAG_BATCH_DIST 250
#define HYDRA_FRAG_PER_FRAME  24
#define HYDRA_FRAG_EMITTERS   3
#define HYDRA_FRAG_MAX_HITS   10
// The share of fragments cover lets through, by the first of these in its penetration material; nothing else lets any
#define HYDRA_FRAG_COVER [["foliage", 0.8], ["cloth", 0.8], ["void", 1], ["\metal.", 0.5], ["glass.", 0.25], ["glass_plate", 0.25], \
    ["plastic", 0.25], ["wood_plate", 0.25], ["metal_plate_thin", 0.25], ["hay", 0.25], ["leather", 0.25]]
// How far a fragment falls over a distance (m), from its release speed (m/s) and drag (its -airFriction): slowed as the
// engine slows a bullet, its fall slowed by the same drag
#define HYDRA_FRAG_DROP(dist,speed,drag) (4.9033 / ((((drag) max 1e-4) * (speed)) ^ 2) * ((exp (2 * ((drag) max 1e-4) * (dist)) - 1) / 2 - ((drag) max 1e-4) * (dist)))
// The share of their reach before fragments thin out with it, and the outline they can hit (m2)
#define HYDRA_FRAG_FULL       0.7
#define HYDRA_AREA_STANDING   0.7
#define HYDRA_AREA_CROUCHED   0.45
#define HYDRA_AREA_PRONE      0.25
// The same for a tyre and a window, half hidden by the vehicle, and the armor config value from which its glass holds
#define HYDRA_AREA_TYRE        0.15
#define HYDRA_AREA_GLASS       0.25
#define HYDRA_VEHICLE_ARMOURED 100
// ACE medical's armour for a bare head or body
#define HYDRA_ARMOUR_SKIN     2
// Scripted warhead wounds each machine applies in a frame
#define DAMAGE_WOUNDS_PER_FRAME 18
