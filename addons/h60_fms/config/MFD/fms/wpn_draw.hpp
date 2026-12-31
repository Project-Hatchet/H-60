// The WEAPONS page, after the MH-60M's CDU: each weapon's name at its key with its status under
// it. The status values come from h60_weapons fnc_updateArmStatus.
#define FMS_WPN_WHITE RGBA256(220,220,220,1.0)
#define FMS_WPN_YELLOW RGBA256(256,256,0,1.0)
#define FMS_WPN_GREY RGBA256(120,120,120,1.0)
#define FMS_WPN_RED RGBA256(256,0,0,1.0)

// SAFETEXT and ARMTEXT carry the ":" on lines whose key switches them
#define FMS_WPN_STATUS(CLASS,ALIGN,X,Y,SLOT,SAFETEXT,ARMTEXT) \
class CLASS##_none { \
	condition = USER_LT(SLOT,1); \
	color[] = FMS_WPN_GREY; \
	TEXT_FMS_SCALED(TXT,X,Y,0.065,ALIGN) \
		source = "static"; \
		text = "NOT INST"; \
	}; \
}; \
class CLASS##_safe { \
	condition = USER_BT(SLOT,0,2); \
	color[] = FMS_WPN_YELLOW; \
	TEXT_FMS_SCALED(TXT,X,Y,0.065,ALIGN) \
		source = "static"; \
		text = SAFETEXT; \
	}; \
}; \
class CLASS##_arm { \
	condition = USER_GT(SLOT,1); \
	color[] = common_green; \
	TEXT_FMS_SCALED(TXT,X,Y,0.065,ALIGN) \
		source = "static"; \
		text = ARMTEXT; \
	}; \
}

// The arrow is there only while the weapon is, as only then does its key open a page.
// The name blinks while the pilot has the weapon selected.
#define FMS_WPN_NAME(CLASS,ALIGN,X,Y,SLOT,NAMETEXT,PAGETEXT,SELECTED) \
class CLASS##_off { \
	condition = USER_LT(SLOT,1); \
	color[] = FMS_WPN_WHITE; \
	TEXT_FMS_SCALED(TXT,X,Y,0.065,ALIGN) \
		source = "static"; \
		text = NAMETEXT; \
	}; \
}; \
class CLASS##_on { \
	condition = USER_GT(SLOT,0); \
	color[] = FMS_WPN_WHITE; \
	TEXT_FMS_SCALED(TXT,X,Y,0.065,ALIGN) \
		source = "static"; \
		text = PAGETEXT; \
	}; \
	class Sel { \
		condition = COND_ISNUMBER(USERMFDV_WPN_SELECTED,SELECTED); \
		type = "group"; \
		blinkingPattern[] = {0.2, 0.2}; \
		blinkingStartsOn = 1; \
		color[] = {0, 0, 0, 1}; \
		TEXT_FMS_SCALED(TXT,X,Y,0.065,ALIGN) \
			source = "static"; \
			text = PAGETEXT; \
		}; \
	}; \
}

TEXT_FMS_C(HEADER_TEXT,0.5,FMS_YHEAD)
	source = "static";
	text = "WEAPONS";
}; // HEADER_TEXT

FMS_WPN_NAME(ROCKETS,"right",FMS_MARGIN_L,FMS_Y1,USERMFDV_WPN_ROCKETS,"ROCKETS","< ROCKETS",1);
FMS_WPN_STATUS(ROCKETS_ST,"right",FMS_MARGIN_L,FMS_Y12,USERMFDV_WPN_ROCKETS,"SAFE","ARM");
FMS_WPN_NAME(GUN,"right",FMS_MARGIN_L,FMS_Y2,USERMFDV_WPN_GUN,"30MM","< 30MM",2);
FMS_WPN_STATUS(GUN_ST,"right",FMS_MARGIN_L,FMS_Y22,USERMFDV_WPN_GUN,"SAFE","ARM");
FMS_WPN_NAME(MINIL,"right",FMS_MARGIN_L,FMS_Y3,USERMFDV_WPN_MINIL,"MINI","< MINI",4);
FMS_WPN_STATUS(MINIL_ST,"right",FMS_MARGIN_L,FMS_Y32,USERMFDV_WPN_MINIL,"SAFE","ARM");

FMS_WPN_NAME(HELLFIRE,"left",FMS_MARGIN_R,FMS_Y1,USERMFDV_WPN_HELLFIRE,"HELLFIRE","HELLFIRE >",3);
FMS_WPN_STATUS(HELLFIRE_ST,"left",FMS_MARGIN_R,FMS_Y12,USERMFDV_WPN_HELLFIRE,"SAFE","ARM");
class MASTER {
	color[] = FMS_WPN_WHITE;
	TEXT_FMS_R(TXT,FMS_MARGIN_R,FMS_Y2)
		source = "static";
		text = "MASTER ARM";
	};
}; // MASTER
FMS_WPN_STATUS(MASTER_ST,"left",FMS_MARGIN_R,FMS_Y22,USERMFDV_WPN_MASTER,"SAFE:","ARM:");
FMS_WPN_NAME(MINIR,"left",FMS_MARGIN_R,FMS_Y3,USERMFDV_WPN_MINIR,"MINI","MINI >",4);
FMS_WPN_STATUS(MINIR_ST,"left",FMS_MARGIN_R,FMS_Y32,USERMFDV_WPN_MINIR,"SAFE","ARM");

// Weapons are held with weight on wheels, unless this is ON (fnc_canFire)
class WOW {
	color[] = FMS_WPN_WHITE;
	TEXT_FMS_L(TXT,FMS_MARGIN_L,FMS_Y5)
		source = "static";
		text = "WOW OVERRIDE";
	};
}; // WOW
class WOW_OFF {
	condition = USER_LT(USERMFDV_WPN_WOWOVRD,1);
	color[] = common_green;
	TEXT_FMS_L(TXT,FMS_MARGIN_L,FMS_Y52)
		source = "static";
		text = ":OFF";
	};
}; // WOW_OFF
class WOW_ON {
	condition = USER_GT(USERMFDV_WPN_WOWOVRD,0);
	color[] = FMS_WPN_RED;
	TEXT_FMS_L(TXT,FMS_MARGIN_L,FMS_Y52)
		source = "static";
		text = ":ON";
	};
}; // WOW_ON

TEXT_FMS_R(BACK,FMS_MARGIN_R,FMS_Y5)
	source = "static";
	text = "RTN >";
}; // R5
