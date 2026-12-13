// A filled rectangle, for the caution / advisory box files
#ifndef CASBOX_RECT
#define CASBOX_RECT(CNAME,X0,Y0,X1,Y1) \
	class CNAME { \
		type = "polygon"; \
		points[] = { { {{X0,Y0},1}, {{X1,Y0},1}, {{X1,Y1},1}, {{X0,Y1},1} } }; \
	};
#endif
