TEXT_FMS_C(HEADER_TEXT,0.5,FMS_YHEAD)
	source = "static";
	text = "MISSION SYSTEMS";
}; // HEADER_TEXT

TEXT_FMS_L(L1,FMS_MARGIN_L,FMS_Y1)
	source = "static";
	text = "< NVG-HUD";
}; // L1

TEXT_FMS_L(L2,FMS_MARGIN_L,FMS_Y2)
	source = "static";
	text = "< CMWS";
}; // L2

TEXT_FMS_R(R1,FMS_MARGIN_R,FMS_Y1)
	source = "userText"; // "EOS >", or "EOS" with none fitted
	sourceIndex = USERMFDT_EOSMENU;
	sourceScale = 1;
}; // R1

TEXT_FMS_R(R2,FMS_MARGIN_R,FMS_Y2)
	source = "static";
	text = "WEAPONS >";
}; // R2

TEXT_FMS_L(L5,FMS_MARGIN_L,FMS_Y5)
	source = "static";
	text = "< MENU";
}; // L5
