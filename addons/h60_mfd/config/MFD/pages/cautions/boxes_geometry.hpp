// The seven caution / advisory boxes of the EICAS page (TM 1-1520-280-10, 2-98): where each
// box sits and how its lines are spaced. Shared by boxes_lines.hpp (the text and the
// unacknowledged bars) and boxes_bold.hpp (the paging arrows and the CAS flag).
//
// Each box has two corners, both fitted by eye in the cockpit (2026-12-13): _TX/_TY is where
// the text of its top line starts, _BX/_BY is the top left of the yellow bar behind that
// line. The two lower side boxes also have _X/_Y, the corner their border is drawn from.
#ifndef CASBOX_PITCH
#define CASBOX_PITCH 0.0367     // one line to the next
#define CASBOX_WIDTH 0.288      // every bar and box is this wide

// upper left, 3 lines
#define CASBOX_UL_TX 0.010
#define CASBOX_UL_TY 0.018
#define CASBOX_UL_BX 0.009
#define CASBOX_UL_BY 0.018
// upper right, 3 lines
#define CASBOX_UR_TX 0.700
#define CASBOX_UR_TY 0.018
#define CASBOX_UR_BX 0.699
#define CASBOX_UR_BY 0.018
// middle left, 6 lines
#define CASBOX_ML_TX 0.038
#define CASBOX_ML_TY 0.448
#define CASBOX_ML_BX 0.035
#define CASBOX_ML_BY 0.448
// middle right, 6 lines
#define CASBOX_MR_TX 0.682
#define CASBOX_MR_TY 0.444
#define CASBOX_MR_BX 0.679
#define CASBOX_MR_BY 0.444
// lower left, 6 lines: the advisories. No bars: an advisory is never unacknowledged
#define CASBOX_LL_X 0.040
#define CASBOX_LL_Y 0.698
#define CASBOX_LL_TX 0.044
#define CASBOX_LL_TY 0.702
// lower right, 6 lines: the overflow box
#define CASBOX_LR_X 0.677
#define CASBOX_LR_Y 0.698
#define CASBOX_LR_TX 0.681
#define CASBOX_LR_TY 0.700
#define CASBOX_LR_BX 0.677
#define CASBOX_LR_BY 0.700
// lower centre, 2 lines
#define CASBOX_LC_TX 0.363
#define CASBOX_LC_TY 0.911
#define CASBOX_LC_BX 0.361
#define CASBOX_LC_BY 0.911

// Text of line I (0 is the top line), from the text corner's TY
#define CASBOX_TEXT_Y(TY,I) (TY-0.007+(CASBOX_PITCH*I))
// The bar behind line I, from the bar corner's BY
#define CASBOX_BAR_TOP(BY,I) (BY+(CASBOX_PITCH*I))
#define CASBOX_BAR_BOTTOM(BY,I) (BY+(CASBOX_PITCH*I)+CASBOX_PITCH-0.003)
// Bottom edge of a box of N lines whose border starts at Y
#define CASBOX_BOTTOM(Y,N) (Y+(CASBOX_PITCH*N))
#endif
