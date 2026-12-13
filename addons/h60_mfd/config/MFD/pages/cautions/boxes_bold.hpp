// The parts of the caution / advisory boxes that are not their lines (boxes_lines.hpp): the
// paging arrows of the two lower boxes and the CAS flag. Included inside the EICAS page of
// pages\bold.hpp.
//
// The page's background picture, data\EICAS.paa, has the borders of the two lower boxes and,
// on the left only, the PAGE label with its arrows. So the left arrows are hidden behind
// black when the advisories fit on one page, and the right ones are drawn here, as the
// picture's mirror image, when the cautions do not.
#include "boxes_geometry.hpp"
#include "boxes_shapes.hpp"

#ifndef CASBOX_TRIANGLE
#define CASBOX_TRIANGLE(CNAME,X0,Y0,X1,Y1,X2,Y2) \
	class CNAME { \
		type = "polygon"; \
		points[] = { { {{X0,Y0},1}, {{X1,Y1},1}, {{X2,Y2},1} } }; \
	};
#endif

class casBoxExtras {
	class advisoryArrowsHidden {
		condition = USER_LT(USERMFDV_BOXLLPAGING,1);
		color[] = common_black;
		CASBOX_RECT(PageLabel,0.004,0.698,0.0335,0.868)
		CASBOX_RECT(BoxTop,0.034,0.662,0.086,0.685)
		CASBOX_RECT(BoxBottom,0.034,0.9235,0.086,0.945)
	};
	class overflowArrows {
		condition = USER_GT(USERMFDV_BOXLRPAGING,0);
		class box {
			color[] = common_yellow;
			CASBOX_TRIANGLE(Up,0.917,0.684,0.9405,0.667,0.964,0.684)
			CASBOX_TRIANGLE(Down,0.917,0.926,0.9405,0.942,0.964,0.926)
		};
		class keys {
			color[] = common_white;
			CASBOX_TRIANGLE(Up,0.971,0.722,0.980,0.704,0.989,0.722)
			CASBOX_TRIANGLE(Down,0.971,0.845,0.980,0.863,0.989,0.845)
			class Label {
				type = "line";
				width = 2;
				points[] = { {{0.968,0.726},1}, {{0.991,0.726},1}, {{0.991,0.840},1}, {{0.968,0.840},1}, {{0.968,0.726},1} };
			};
		};
	};

	// CAS flag under the overflow box: the caution / advisory data is suspect
	class casFlag {
		condition = USER_GT(USERMFDV_CASFLAG,0);
		class red {
			color[] = common_red;
			CASBOX_RECT(Polygon,CASBOX_LR_X,CASBOX_BOTTOM(CASBOX_LR_Y,6)+0.015,CASBOX_LR_X+0.047,CASBOX_BOTTOM(CASBOX_LR_Y,6)+0.047)
		};
		class black {
			color[] = common_black;
			TEXT_LEFT_SCALED(Text,CASBOX_LR_X+0.004,CASBOX_BOTTOM(CASBOX_LR_Y,6)+0.011,"CAS",0.035)
		};
	};
};
