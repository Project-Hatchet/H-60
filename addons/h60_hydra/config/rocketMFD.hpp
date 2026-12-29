#ifndef OFFSET_Y
#define OFFSET_Y -0.01
#endif

// The pylon picture of a rocket pod on the weapons page. CODE is the rocket type code shown in it.
#define ROCKET_PICTURE(CODE) \
class Draw \
{ \
	color[] = common_black; \
	COLORED_POLYGON(BG,-0.25*0.1,(-0.9*0.1)-0.01,0.5*0.1,1.75*0.1,common_black) \
	class white { \
		color[] = common_white; \
		class Rails { \
			type="line"; \
			width = 2; \
			points[] ={ \
				{{-0.25 * 0.1, -0.90 * 0.1 + OFFSET_Y},1}, \
				{{ 0.25 * 0.1, -0.90 * 0.1 + OFFSET_Y},1}, \
				{{ 0.25 * 0.1,  0.85 * 0.1 + OFFSET_Y},1}, \
				{{-0.25 * 0.1,  0.85 * 0.1 + OFFSET_Y},1}, \
				{{-0.25 * 0.1, -0.90 * 0.1 + OFFSET_Y},1} \
			}; \
		}; \
		TEXT_MID_SCALED(LSRTEXT,(0*0.1),-0.05+OFFSET_Y,CODE,0.05) \
		TEXT_MID_SCALED_SOURCE(AMMO,(0*0.1),0+OFFSET_Y,0.05,"PylonAmmo",0,1,0) \
	}; \
};

// One zone's row in the pod picture: type code and rounds left. ROW is its height in the box.
#define ROCKET_ZONE_ROW(CODE,ROW) \
		TEXT_MID_SCALED(LSRTEXT,-0.017,ROW+OFFSET_Y,CODE,0.035) \
		TEXT_MID_SCALED_SOURCE(AMMO,0.022,ROW+OFFSET_Y,0.035,"PylonAmmo",0,1,0)

// Zone A draws the pod's box and the top row; zones B and E add their rows at the same place.
#define ROCKET_ZONE_A_PICTURE(CODE) \
class Draw \
{ \
	color[] = common_black; \
	COLORED_POLYGON(BG,-0.04,(-0.9*0.1)-0.01,0.08,1.75*0.1,common_black) \
	class white { \
		color[] = common_white; \
		class Rails { \
			type="line"; \
			width = 2; \
			points[] ={ \
				{{-0.04, -0.90 * 0.1 + OFFSET_Y},1}, \
				{{ 0.04, -0.90 * 0.1 + OFFSET_Y},1}, \
				{{ 0.04,  0.85 * 0.1 + OFFSET_Y},1}, \
				{{-0.04,  0.85 * 0.1 + OFFSET_Y},1}, \
				{{-0.04, -0.90 * 0.1 + OFFSET_Y},1} \
			}; \
		}; \
		ROCKET_ZONE_ROW(CODE,-0.085) \
	}; \
};

#define ROCKET_ZONE_PICTURE(CODE,ROW) \
class Draw \
{ \
	color[] = common_black; \
	class white { \
		color[] = common_white; \
		ROCKET_ZONE_ROW(CODE,ROW) \
	}; \
};
