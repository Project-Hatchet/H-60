// LASER CONTROL, behind EOS CONTROL (flir_draw.hpp), after the MH-60M's CDU page. The values
// are written by h60_flir fnc_updateEosText. MASTER ARM here is the laser's own.
// Each label is level with its key, with its value on the half-row under it.
TEXT_FMS_C(HEADER_TEXT,0.5,FMS_YHEAD)
	source = "static";
	text = "LASER CONTROL";
}; // HEADER_TEXT

TEXT_FMS_R(BACK,FMS_MARGIN_R,FMS_Y5)
	source = "static";
	text = "RTN >";
}; // R5

class labels {
	color[] = RGBA256(220,220,220,1.0);
	TEXT_FMS_L(L1_LBL,FMS_MARGIN_L,FMS_Y1)
		source = "static";
		text = "MASTER ARM";
	}; // L1_LBL
	TEXT_FMS_L(L2_LBL,FMS_MARGIN_L,FMS_Y2)
		source = "static";
		text = "LRF/D";
	}; // L2_LBL
	TEXT_FMS_L(L3_LBL,FMS_MARGIN_L,FMS_Y3)
		source = "static";
		text = "LRF/D MODE";
	}; // L3_LBL
	TEXT_FMS_L(L4_LBL,FMS_MARGIN_L,FMS_Y4)
		source = "static";
		text = "LAST RANGE";
	}; // L4_LBL
	TEXT_FMS_L(L5,FMS_MARGIN_L,FMS_Y5)
		source = "static";
		text = "< LASER CODES";
	}; // L5
	// Its page is still to be built
	TEXT_FMS_R(R2,FMS_MARGIN_R,FMS_Y2)
		source = "static";
		text = "LP CNTL >";
	}; // R2
}; // labels

class values {
	color[] = common_green;
	TEXT_FMS_L(L1,FMS_MARGIN_L,FMS_Y12)
		source = "userText";
		sourceIndex = USERMFDT_LSRARM;
		sourceScale = 1;
	}; // L1
	TEXT_FMS_L(L2,FMS_MARGIN_L,FMS_Y22)
		source = "userText";
		sourceIndex = USERMFDT_LSRON;
		sourceScale = 1;
	}; // L2
	// The only mode for now, so no ":" and no key
	TEXT_FMS_L(L3,FMS_MARGIN_L,FMS_Y32)
		source = "static";
		text = "DESIGNATE";
	}; // L3
	TEXT_FMS_L(L4,FMS_MARGIN_L,FMS_Y42)
		source = "userText";
		sourceIndex = USERMFDT_LSRRANGE;
		sourceScale = 1;
	}; // L4
}; // values

class safe {
	color[] = RGBA256(256,256,0,1.0);
	TEXT_FMS_L(L1,FMS_MARGIN_L,FMS_Y12)
		source = "userText";
		sourceIndex = USERMFDT_LSRSAFE;
		sourceScale = 1;
	}; // L1
}; // safe
