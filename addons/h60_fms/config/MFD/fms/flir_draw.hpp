// EOS CONTROL, after the MH-60M's CDU page. The values are written by h60_flir fnc_updateEosText.
// Each label is level with its key, with its value on the half-row under it.
TEXT_FMS_C(HEADER_TEXT,0.5,FMS_YHEAD)
	source = "static";
	text = "EOS CONTROL";
}; // HEADER_TEXT

TEXT_FMS_R(BACK,FMS_MARGIN_R,FMS_Y5)
	source = "static";
	text = "RTN >";
}; // R5

// The pages open from the right, away from ON/STANDBY: a missed press there stowed the EOS
class labels {
	color[] = RGBA256(220,220,220,1.0);
	TEXT_FMS_L(L1_LBL,FMS_MARGIN_L,FMS_Y1)
		source = "static";
		text = "ON/STANDBY";
	}; // L1_LBL
	TEXT_FMS_R(R2,FMS_MARGIN_R,FMS_Y2)
		source = "static";
		text = "SCAN CNTL >";
	}; // R2
	TEXT_FMS_R(R3,FMS_MARGIN_R,FMS_Y3)
		source = "static";
		text = "LASER CNTL >";
	}; // R3
	TEXT_FMS_R(R4,FMS_MARGIN_R,FMS_Y4)
		source = "static";
		text = "PT CONTROL >";
	}; // R4
}; // labels

class values {
	color[] = common_green;
	TEXT_FMS_L(L1,FMS_MARGIN_L,FMS_Y12)
		source = "userText";
		sourceIndex = USERMFDT_EOSSTATE;
		sourceScale = 1;
	}; // L1
}; // values
