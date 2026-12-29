// CMWS CONTROL, after the UH-60M's FMS page: the counts, and the dispensers' SAFE / ARM and
// AUTO / BYPASS switches. The values come from h60_weapons fnc_getCmwsLines.
// Each label is level with its key, with its value on the half-row under it.
TEXT_FMS_C(HEADER_TEXT,0.5,FMS_YHEAD)
	source = "static";
	text = "CMWS CONTROL";
}; // HEADER_TEXT

TEXT_FMS_R(BACK,FMS_MARGIN_R,FMS_Y5)
	source = "static";
	text = "RTN >";
}; // R5

class labels {
	color[] = RGBA256(220,220,220,1.0);
	TEXT_FMS_L(L1_LBL,FMS_MARGIN_L,FMS_Y1)
		source = "static";
		text = "CHAFF";
	}; // L1_LBL
	TEXT_FMS_L(L2_LBL,FMS_MARGIN_L,FMS_Y2)
		source = "static";
		text = "DISP";
	}; // L2_LBL
	TEXT_FMS_R(R1_LBL,FMS_MARGIN_R,FMS_Y1)
		source = "static";
		text = "FLARE";
	}; // R1_LBL
	TEXT_FMS_R(R2_LBL,FMS_MARGIN_R,FMS_Y2)
		source = "static";
		text = "MODE";
	}; // R2_LBL
}; // labels

class values {
	color[] = common_green;
	TEXT_FMS_L(L1,FMS_MARGIN_L,FMS_Y12)
		source = "userText";
		sourceIndex = USERMFDT_FMS1;
		sourceScale = 1;
	}; // L1
	TEXT_FMS_R(R1,FMS_MARGIN_R,FMS_Y12)
		source = "userText";
		sourceIndex = USERMFDT_FMS2;
		sourceScale = 1;
	}; // R1
	TEXT_FMS_L(L2,FMS_MARGIN_L,FMS_Y22)
		source = "userText";
		sourceIndex = USERMFDT_FMS4;
		sourceScale = 1;
	}; // L2
	TEXT_FMS_R(R2,FMS_MARGIN_R,FMS_Y22)
		source = "userText";
		sourceIndex = USERMFDT_FMS5;
		sourceScale = 1;
	}; // R2
}; // values

class safe {
	color[] = RGBA256(256,256,0,1.0);
	TEXT_FMS_L(L2,FMS_MARGIN_L,FMS_Y22)
		source = "userText";
		sourceIndex = USERMFDT_FMS3;
		sourceScale = 1;
	}; // L2
}; // safe
