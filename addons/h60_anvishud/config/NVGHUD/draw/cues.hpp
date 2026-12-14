// The MH-60M's extras (NVGHUD_MH, cfgVehicles.hpp): cues laid over the outside world, on the
// bones of bones\cues.hpp. They are not part of the real HUD-24T; they came over from the
// MH-60M's old helmet display when it took this layout.

// The active waypoint: its name over the navigation block, and a home plate where it is
TEXT_MID_SCALED_USERTEXT(WaypointName,0.87,0.77-0.05,USERMFDT_WPNAME,0.05)
class WaypointPlate {
	condition = "wpvalid";
	class Plate {
		type="line";
		width = 3;
		points[] ={
			{"WPPoint", { 0   , -0.001},1},
			{"WPPoint", { 0   ,  0.001},1},{},
			{"WPPoint", { 0   , -0.025},1},
			{"WPPoint", { 0.025, 0.0},1},
			{"WPPoint", { 0.015, 0.015},1},
			{"WPPoint", {-0.015, 0.015},1},
			{"WPPoint", {-0.025, 0.0},1},
			{"WPPoint", { 0   , -0.025},1}
		}; // points
	}; // Plate
}; // WaypointPlate

// Where the FLIR is looking, once it is deployed (h60_flir's fnc_perSecond): a triangle,
// with four ticks around it while the laser is firing
class FlirLineOfSight {
	condition = USER_GT(USERMFDV_HMD_FLIRCUE,0);
	class Triangle {
		type="line";
		width = 3;
		points[] ={
			{"PilotCameraToView", { 0.02, -0.015}, 1},
			{"PilotCameraToView", { 0,     0.015}, 1},
			{"PilotCameraToView", {-0.02, -0.015}, 1},
			{"PilotCameraToView", { 0.02, -0.015}, 1}
		}; // points
	}; // Triangle
	class LaserOn {
		condition="laseron";
		class Ticks {
			type="line";
			width = 3;
			points[] ={
				{"PilotCameraToView", {-0.04, -0.04}, 1},
				{"PilotCameraToView", {-0.02, -0.02}, 1},{},
				{"PilotCameraToView", {0.04, 0.04}, 1},
				{"PilotCameraToView", {0.02, 0.02}, 1},{},
				{"PilotCameraToView", {-0.04,0.04}, 1},
				{"PilotCameraToView", {-0.02,0.02}, 1},{},
				{"PilotCameraToView", {0.04,-0.04}, 1},
				{"PilotCameraToView", {0.02,-0.02}, 1}
			}; // points
		}; // Ticks
	}; // LaserOn
}; // FlirLineOfSight

// The selected weapon: its name and rounds on the left, and its aiming mark. Only with a
// gun, rockets or missiles selected, so an unarmed aircraft shows nothing
#ifndef HUD_WEAPON_READOUT
#define HUD_WEAPON_READOUT \
	TEXT_LEFT_SCALED_SRC(WeaponName,0.05,0.60,0.05) \
		source = "weapon"; \
		sourceScale = 1; \
		text = ""; \
	}; \
	TEXT_LEFT_SCALED_SRC(WeaponRounds,0.05,0.65,0.05) \
		source = "ammo"; \
		sourceScale = 1; \
	};
#endif
class MGun
{
	condition = "mgun";
	HUD_WEAPON_READOUT
	class Circle
	{
		type = "line";
		width = 8;
		points[] = {{"ImpactPoint", {0.025, 0}, 1}, {"ImpactPoint", {0.01, 0}, 1}, {}, {"ImpactPoint", {0, 0.0245726}, 1}, {"ImpactPoint", {0, 0.00982906}, 1}, {}, {"ImpactPoint", {-0.025, 0}, 1}, {"ImpactPoint", {-0.01, 0}, 1}, {}, {"ImpactPoint", {0, -0.0245726}, 1}, {"ImpactPoint", {0, -0.00982906}, 1}, {}, {"ImpactPoint", {0, -0.00982906}, 1}, {"ImpactPoint", {0.005, -0.00851197}, 1}, {"ImpactPoint", {0.00866, -0.00491453}, 1}, {"ImpactPoint", {0.01, 0}, 1}, {"ImpactPoint", {0.00866, 0.00491453}, 1}, {"ImpactPoint", {0.005, 0.00851197}, 1}, {"ImpactPoint", {0, 0.00982906}, 1}, {"ImpactPoint", {-0.005, 0.00851197}, 1}, {"ImpactPoint", {-0.00866, 0.00491453}, 1}, {"ImpactPoint", {-0.01, 0}, 1}, {"ImpactPoint", {-0.00866, -0.00491453}, 1}, {"ImpactPoint", {-0.005, -0.00851197}, 1}, {"ImpactPoint", {0, -0.00982906}, 1}};
	};
}; // MGun
class Rockets
{
	condition = "rocket";
	HUD_WEAPON_READOUT
	class Cross
	{
		type = "line";
		width = 4;
		points[] = {
			{"ImpactPoint", {0.025, 0.0}, 1},
			{"ImpactPoint", {0.005, 0.0}, 1}, {},
			{"ImpactPoint", {-0.025, 0.0}, 1},
			{"ImpactPoint", {-0.005, 0.0}, 1}, {},
			{"ImpactPoint", {0.0, 0.025}, 1},
			{"ImpactPoint", {0.0, 0.005}, 1}, {},
			{"ImpactPoint", {0.0, -0.025}, 1},
			{"ImpactPoint", {0.0, -0.005}, 1}, {}
		};
	};
}; // Rockets
class ATMissile
{
	condition = "ATmissile";
	HUD_WEAPON_READOUT
	class Brackets
	{
		type = "line";
		width = 8;
		points[] = {{"ForwardVector", {-0.15, -0.147436}, 1}, {"ForwardVector", {-0.15, -0.127778}, 1}, {}, {"ForwardVector", {-0.15, 0.147436}, 1}, {"ForwardVector", {-0.15, 0.127778}, 1}, {}, {"ForwardVector", {0.15, -0.147436}, 1}, {"ForwardVector", {0.15, -0.127778}, 1}, {}, {"ForwardVector", {0.15, 0.147436}, 1}, {"ForwardVector", {0.15, 0.127778}, 1}, {}, {"ForwardVector", {-0.15, -0.147436}, 1}, {"ForwardVector", {-0.13, -0.147436}, 1}, {}, {"ForwardVector", {-0.15, 0.147436}, 1}, {"ForwardVector", {-0.13, 0.147436}, 1}, {}, {"ForwardVector", {0.15, -0.147436}, 1}, {"ForwardVector", {0.13, -0.147436}, 1}, {}, {"ForwardVector", {0.15, 0.147436}, 1}, {"ForwardVector", {0.13, 0.147436}, 1}};
	};
}; // ATMissile
