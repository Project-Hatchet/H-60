// Bones that follow the outside world, for the cues drawn over it (draw\cues.hpp): the
// active waypoint, where the FLIR is looking, and where the selected weapon will hit.
//
// The rest of this display is the HUD-24T's own symbology, which is not laid over the world
// (its aircraft reference sits above the centre). These are: the display is centred on the
// line of sight, so that is {0.5, 0.5}, and ten degrees is 0.1 m * tan 10 / HMD_SIZE of
// its width away from it.
#ifndef HUD_WORLD_10DEG
#define HUD_WORLD_10DEG 0.3206
#endif
class WPPoint
{
	type = "vector";
	source = "wppointtoview";
	pos0[] = {0.5, 0.5};
	pos10[] = {0.5+HUD_WORLD_10DEG, 0.5+HUD_WORLD_10DEG};
}; // WPPoint
class PilotCameraToView: WPPoint
{
	source = "pilotcameratoview";
}; // PilotCameraToView
class ImpactPoint: WPPoint
{
	source = "impactpointtoview";
}; // ImpactPoint
class ForwardVector: WPPoint
{
	source = "forward";
}; // ForwardVector
