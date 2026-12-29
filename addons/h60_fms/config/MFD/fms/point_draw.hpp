// EOS POINT CONTROL, behind EOS CONTROL (flir_draw.hpp), after the MH-60M's CDU page: the point
// the EOS is looking at. The values are written by fnc_perSecond from h60_flir fnc_getPointLines.
TEXT_FMS_C(HEADER_TEXT,0.5,FMS_YHEAD)
	source = "static";
	text = "EOS POINT CONTROL";
}; // HEADER_TEXT

TEXT_FMS_R(BACK,FMS_MARGIN_R,FMS_Y5)
	source = "static";
	text = "RTN >";
}; // R5

class labels {
	color[] = RGBA256(220,220,220,1.0);
	TEXT_FMS_L(POSN_LBL,FMS_MARGIN_L,FMS_Y1)
		source = "static";
		text = "PT POSN";
	}; // POSN_LBL
	TEXT_FMS_L(BRG_LBL,FMS_MARGIN_L,FMS_Y2)
		source = "static";
		text = "BRG/DIST";
	}; // BRG_LBL
	TEXT_FMS_R(ELEV_LBL,FMS_MARGIN_R,FMS_Y2)
		source = "static";
		text = "ELEV";
	}; // ELEV_LBL
}; // labels

class values {
	color[] = common_green;
	TEXT_FMS_L(POSN,FMS_MARGIN_L,FMS_Y12)
		source = "userText";
		sourceIndex = USERMFDT_FMS1;
		sourceScale = 1;
	}; // POSN
	TEXT_FMS_L(BRG,FMS_MARGIN_L,FMS_Y22)
		source = "userText";
		sourceIndex = USERMFDT_FMS2;
		sourceScale = 1;
	}; // BRG
	TEXT_FMS_R(ELEV,FMS_MARGIN_R,FMS_Y22)
		source = "userText";
		sourceIndex = USERMFDT_FMS3;
		sourceScale = 1;
	}; // ELEV
}; // values

// What points the EOS: green when in use, written by h60_flir fnc_updateEosText
class FPLN_off {
	condition = COND_ISNOT(USERMFDV_EOSPOINT,2);
	color[] = RGBA256(220,220,220,1.0);
	TEXT_FMS_L(TXT,FMS_MARGIN_L,FMS_Y3)
		source = "userText";
		sourceIndex = USERMFDT_PTFPLN;
		sourceScale = 1;
	};
}; // FPLN_off
class FPLN_on {
	condition = COND_ISNUMBER(USERMFDV_EOSPOINT,2);
	color[] = common_green;
	TEXT_FMS_L(TXT,FMS_MARGIN_L,FMS_Y3)
		source = "userText";
		sourceIndex = USERMFDT_PTFPLN;
		sourceScale = 1;
	};
}; // FPLN_on
class MAN_off {
	condition = COND_ISNOT(USERMFDV_EOSPOINT,1);
	color[] = RGBA256(220,220,220,1.0);
	TEXT_FMS_L(TXT,FMS_MARGIN_L,FMS_Y4)
		source = "userText";
		sourceIndex = USERMFDT_PTMAN;
		sourceScale = 1;
	};
}; // MAN_off
class MAN_on {
	condition = COND_ISNUMBER(USERMFDV_EOSPOINT,1);
	color[] = common_green;
	TEXT_FMS_L(TXT,FMS_MARGIN_L,FMS_Y4)
		source = "userText";
		sourceIndex = USERMFDT_PTMAN;
		sourceScale = 1;
	};
}; // MAN_on
class TGT_off {
	condition = COND_ISNOT(USERMFDV_EOSPOINT,3);
	color[] = RGBA256(220,220,220,1.0);
	TEXT_FMS_R(TXT,FMS_MARGIN_R,FMS_Y3)
		source = "userText";
		sourceIndex = USERMFDT_PTTGT;
		sourceScale = 1;
	};
}; // TGT_off
class TGT_on {
	condition = COND_ISNUMBER(USERMFDV_EOSPOINT,3);
	color[] = common_green;
	TEXT_FMS_R(TXT,FMS_MARGIN_R,FMS_Y3)
		source = "userText";
		sourceIndex = USERMFDT_PTTGT;
		sourceScale = 1;
	};
}; // TGT_on
