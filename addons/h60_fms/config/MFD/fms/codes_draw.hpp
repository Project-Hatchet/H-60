// LASER CODES, behind LASER CONTROL (laser_draw.hpp), after the MH-60M's CDU page. The DSG and
// LST lines are written by h60_flir fnc_updateEosText. The codes are the first four of
// hct_h60_weapons_laserCodes (h60_weapons XEH_preInit); E and F are not shown.
TEXT_FMS_C(HEADER_TEXT,0.5,FMS_YHEAD)
	source = "static";
	text = "LASER CODES";
}; // HEADER_TEXT

TEXT_FMS_R(BACK,FMS_MARGIN_R,FMS_Y5)
	source = "static";
	text = "RTN >";
}; // R5

class labels {
	color[] = RGBA256(220,220,220,1.0);
	TEXT_FMS_L(L1,FMS_MARGIN_L,FMS_Y1)
		source = "userText";
		sourceIndex = USERMFDT_DSG1OFF;
		sourceScale = 1;
	}; // L1
	TEXT_FMS_L(L2,FMS_MARGIN_L,FMS_Y2)
		source = "userText";
		sourceIndex = USERMFDT_DSG2OFF;
		sourceScale = 1;
	}; // L2
	TEXT_FMS_L(A_LBL,FMS_MARGIN_L,FMS_Y3)
		source = "static";
		text = "A";
	}; // A_LBL
	TEXT_FMS_R(B_LBL,FMS_MARGIN_R,FMS_Y3)
		source = "static";
		text = "B";
	}; // B_LBL
	TEXT_FMS_L(C_LBL,FMS_MARGIN_L,FMS_Y4)
		source = "static";
		text = "C";
	}; // C_LBL
	TEXT_FMS_R(D_LBL,FMS_MARGIN_R,FMS_Y4)
		source = "static";
		text = "D";
	}; // D_LBL
}; // labels

class values {
	color[] = common_green;
	TEXT_FMS_L(L1,FMS_MARGIN_L,FMS_Y1)
		source = "userText";
		sourceIndex = USERMFDT_DSG1ON;
		sourceScale = 1;
	}; // L1
	TEXT_FMS_L(L2,FMS_MARGIN_L,FMS_Y2)
		source = "userText";
		sourceIndex = USERMFDT_DSG2ON;
		sourceScale = 1;
	}; // L2
	TEXT_FMS_R(R1,FMS_MARGIN_R,FMS_Y1)
		source = "userText";
		sourceIndex = USERMFDT_LSTCODE;
		sourceScale = 1;
	}; // R1
	TEXT_FMS_L(A,FMS_MARGIN_L,FMS_Y32)
		source = "static";
		text = "1111";
	}; // A
	TEXT_FMS_R(B,FMS_MARGIN_R,FMS_Y32)
		source = "static";
		text = "1112";
	}; // B
	TEXT_FMS_L(C,FMS_MARGIN_L,FMS_Y42)
		source = "static";
		text = "1113";
	}; // C
	TEXT_FMS_R(D,FMS_MARGIN_R,FMS_Y42)
		source = "static";
		text = "1114";
	}; // D
}; // values
