class hook {
	condition = COND_ISNUMBER(USERMFDV_TAC_MOVE,2);
	color[] = common_black;
	COLORED_POLYGON(background,(0.5-0.15),0.99-0.16,0.3,0.16,common_black)
	class white {
		color[] = common_white;
		TEXT_MID_SCALED_USERTEXT(L0,0.5,0.99-0.16,USERMFDT_HOOK1,TAC_LINE_HEIGHT)
		TEXT_MID_SCALED_USERTEXT(L1,0.5,0.99-0.12,USERMFDT_HOOK2,TAC_LINE_HEIGHT)
		TEXT_MID_SCALED_USERTEXT(L2,0.5,0.99-0.08,USERMFDT_HOOK3,TAC_LINE_HEIGHT)
		TEXT_MID_SCALED_USERTEXT(L3,0.5,0.99-0.04,USERMFDT_HOOK4,TAC_LINE_HEIGHT)
		class border {
            type="line";
            width = 2;
            points[] ={
                {{0.5-0.15,0.99-0.16},1},
                {{0.5+0.15,0.99-0.16},1},
                {{0.5+0.15,0.99-0.00},1},
                {{0.5-0.15,0.99-0.00},1},
                {{0.5-0.15,0.99-0.16},1}
            };
		};
	};
};
