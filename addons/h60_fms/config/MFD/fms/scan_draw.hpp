// SCAN CONTROL, behind EOS CONTROL (flir_draw.hpp). The values are written by h60_flir fnc_updateEosText.
// Each label is level with its key, with its value on the half-row under it.
TEXT_FMS_C(HEADER_TEXT,0.5,FMS_YHEAD)
	source = "static";
	text = "SCAN CONTROL";
}; // HEADER_TEXT

TEXT_FMS_R(BACK,FMS_MARGIN_R,FMS_Y5)
	source = "static";
	text = "RTN >";
}; // R5

class labels {
	color[] = RGBA256(220,220,220,1.0);
	TEXT_FMS_R(R1_LBL,FMS_MARGIN_R,FMS_Y1)
		source = "static";
		text = "SCAN RATE";
	}; // R1_LBL
	TEXT_FMS_R(R2_LBL,FMS_MARGIN_R,FMS_Y2)
		source = "static";
		text = "SCAN WIDTH";
	}; // R2_LBL
	TEXT_FMS_R(R3_LBL,FMS_MARGIN_R,FMS_Y3)
		source = "static";
		text = "SCAN MODE";
	}; // R3_LBL
}; // labels

class values {
	color[] = common_green;
	TEXT_FMS_R(R1,FMS_MARGIN_R,FMS_Y12)
		source = "userText";
		sourceIndex = USERMFDT_EOSRATE;
		sourceScale = 1;
	}; // R1
	TEXT_FMS_R(R2,FMS_MARGIN_R,FMS_Y22)
		source = "userText";
		sourceIndex = USERMFDT_EOSWIDTH;
		sourceScale = 1;
	}; // R2
	TEXT_FMS_R(R3,FMS_MARGIN_R,FMS_Y32)
		source = "userText";
		sourceIndex = USERMFDT_EOSSCAN;
		sourceScale = 1;
	}; // R3
}; // values
