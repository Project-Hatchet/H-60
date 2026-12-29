class pylonsBackground {
	color[] = common_black;
	COLORED_POLYGON(GUNS,0.44,0.75,0.12,0.11,common_black)
	COLORED_POLYGON(FLIR,0.47,0.69,0.06,0.06,common_black)
	COLORED_POLYGON(CM,0.45,0.86,0.1,0.1,common_black)
	COLORED_POLYGON(STA1,0.30-10,0.76,0.1,0.2,common_black)
	COLORED_POLYGON(STA2,0.60-10,0.76,0.1,0.2,common_black)
	class white {
		color[] = common_white;
		class lines {
			type="line";
			width = 2;
			points[] ={
				//wings
				{{0.30, 0.86}, 1},
				{{0.70, 0.86}, 1},{},
				{{0.4,0.86-0.01}, 1},{{0.4,0.86+0.01}, 1},{},
				{{0.6,0.86-0.01}, 1},{{0.6,0.86+0.01}, 1},{},
				{{0.33,0.86-0.01}, 1},{{0.33,0.86+0.01}, 1},{},
				{{0.67,0.86-0.01}, 1},{{0.67,0.86+0.01}, 1},{},
				//guns
				{{0.44, 0.86}, 1},
				{{0.44, 0.75}, 1},
				{{0.56, 0.75}, 1},
				{{0.56, 0.86}, 1},{},
				//flir
				{{0.47, 0.75}, 1},
				{{0.47, 0.69}, 1},
				{{0.53, 0.69}, 1},
				{{0.53, 0.75}, 1},{},
				//cm
				{{0.45, 0.86}, 1},
				{{0.45, 0.96}, 1},
				{{0.55, 0.96}, 1},
				{{0.55, 0.86}, 1}
			};
		}; // lines
		class Pylon1
		{
			type = "pylonicon";
			pos[] = {{0.4,0.87},1};
			pylon = 1;
			name = "HCT_H60";
		}; // Pylon1
		class Pylon2
		{
			type = "pylonicon";
			pos[] = {{0.6,0.87},1};
			pylon = 2;
			name = "HCT_H60";
		}; // Pylon2
		// Rocket zones B (3/4) and E (5/6) draw their rows inside zone A's box
		class Pylon3
		{
			type = "pylonicon";
			pos[] = {{0.4,0.87},1};
			pylon = 3;
			name = "HCT_H60";
		}; // Pylon3
		class Pylon4
		{
			type = "pylonicon";
			pos[] = {{0.6,0.87},1};
			pylon = 4;
			name = "HCT_H60";
		}; // Pylon4
		class Pylon5
		{
			type = "pylonicon";
			pos[] = {{0.4,0.87},1};
			pylon = 5;
			name = "HCT_H60";
		}; // Pylon5
		class Pylon6
		{
			type = "pylonicon";
			pos[] = {{0.6,0.87},1};
			pylon = 6;
			name = "HCT_H60";
		}; // Pylon6
		TEXT_MID_SCALED(LSR,0.5,0.62+0.07,"LSR",0.05)

		TEXT_MID_SCALED(GUNS,0.5,0.69+0.07,"GUNS",0.05)
		TEXT_MID_SCALED_SOURCE(GUNSAMMO,0.5,0.73+0.07,0.05,"ammo",2,1,0)

		TEXT_MID_SCALED(CM,0.5,0.79+0.07,"CM",0.05)
		TEXT_MID_SCALED_SOURCE(CMAMMO,0.5,0.83+0.07,0.05,"ammo",0,1,0)
	};
	class red {
		color[] = common_red;
		// the engine defines pylonSelectedN only for stations the aircraft has;
		// referencing missing ones errors in the MFD evaluator on every spawn.
		// Only the DAP draws this page; it has two stations of three slots (Pylons.hpp).
		class gun {
			condition = "(1 - pylonSelected1 - pylonSelected2 - pylonSelected3 - pylonSelected4 - pylonSelected5 - pylonSelected6) * mgun";
			class poly {
				type = "polygon";
				points[] = {
					{
						{{0.5 + -0.015, 0.74 + 0.00},1},
						{{0.5 +  0.000, 0.74 + 0.02},1},
						{{0.5 +  0.015, 0.74 + 0.00},1}
					}
				};
			};
		};
		class laser {
			condition = "1 - pylonSelected1 - pylonSelected2 - pylonSelected3 - pylonSelected4 - pylonSelected5 - pylonSelected6 - mgun";
			class poly {
				type = "polygon";
				points[] = {
					{
						{{0.5 + -0.015, 0.68 + 0.00},1},
						{{0.5 +  0.000, 0.68 + 0.02},1},
						{{0.5 +  0.015, 0.68 + 0.00},1}
					}
				};
			};
		};
		class sta1 {
			condition = "pylonSelected1 + pylonSelected3 + pylonSelected5";
			class poly {
				type = "polygon";
				points[] = {
					{
						{{0.40 + -0.015, 0.74 + 0.00},1},
						{{0.40 +  0.000, 0.74 + 0.02},1},
						{{0.40 +  0.015, 0.74 + 0.00},1}
					}
				};
			};
		};
		class sta2 {
			condition = "pylonSelected2 + pylonSelected4 + pylonSelected6";
			class poly {
				type = "polygon";
				points[] = {
					{
						{{0.60 + -0.015, 0.74 + 0.00},1},
						{{0.60 +  0.000, 0.74 + 0.02},1},
						{{0.60 +  0.015, 0.74 + 0.00},1}
					}
				};
			};
		}; // sta2
	};
};

class red {
	color[] = {1,0,0,1};
	class hang1 {
	  condition = USER_GT(USERMFDV_STNHANGL,0);
		class cross {
			type="line";
			width = 7;
			points[] ={
				{{0.3 +0.05, 0.7},1},
				{{0.45+0.05, 0.9},1},{},
				{{0.3 +0.05, 0.9},1},
				{{0.45+0.05, 0.7},1}
			};
		}; // Cross
	}; // hang1
	class hang2 {
	  condition = USER_GT(USERMFDV_STNHANGR,0);
		class cross {
			type="line";
			width = 7;
			points[] ={
				{{0.55-0.05, 0.7},1},
				{{0.7 -0.05, 0.9},1},{},
				{{0.55-0.05, 0.9},1},
				{{0.7 -0.05, 0.7},1}
			};
		}; // Cross
	};
};
