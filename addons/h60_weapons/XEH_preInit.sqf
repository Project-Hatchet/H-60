#include "script_component.hpp"

ADDON = false;

#include "XEH_PREP.hpp"

GVAR(pylonPositionParams) = [];
GVAR(irLaserPFH) = -1;
GVAR(laserEmitters) = [];

// CMWS (fnc_cmwsMissile)
GVAR(missiles) = [];
GVAR(heatSeekers) = createHashMap;
GVAR(cmwsPFH) = -1;

hct_h60_weapons_laserCodes = [
	1111,
	1112,
	1113,
	1114,
	1115,
	1116
];
hct_h60_weapons_laserCodeLetters = [
	'A','B','C','D','E','F'
];

ADDON = true;
