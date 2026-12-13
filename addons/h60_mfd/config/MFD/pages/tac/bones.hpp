#ifndef YMOD
#define YMOD (1/0.75)
#endif
#ifndef YMIN
#define YMIN 0.25*(YMOD/2)
#endif

class TAC_CENTER {
    type="linear";
	source="user";
	sourceIndex=USERMFDV_TAC_CENTER;
	sourceScale=1;
	min=0;
	max=1;
    minPos[]={0.5,0.7};
    maxPos[]={0.5,0.5};
};
class TAC_OFFSET_CENTER
{
    type = "fixed";
    pos[]={0.5,0.5};
};
class TAC_HeadingRotation {
	type="rotational";
	source="heading";
	sourceScale = 1;
	center[] = {0,0};
	min = "-360";
	max = "360";
	minAngle = 360;
	maxAngle = -360;
	aspectRatio = 1/0.725;
};
class TAC_North {
	type="rotational";
	source="heading";
	sourceScale = 1;
	center[] = {BEZEL_XB2,BEZEL_Y5+0.1};
	min = "0";
	max = "360";
	minAngle = 0;
	maxAngle = -360;
	aspectRatio = 1/0.725;
};
class TAC_HeadingRotationHeli {
	type="rotational";
	source="heading";
	sourceScale = 1;
	center[] = {0,0};
	min = "-360";
	max = "360";
	minAngle = -360;
	maxAngle = 360;
	aspectRatio = 1/0.725;
};
class TAC_SELF_DIR {
    type="linear";
	source="user";
	sourceIndex=USERMFDV_TACSHIPX;
	sourceScale=1;
	min=-30;
	max= 30;
	minPos[]={0.5-15, 0};
	maxPos[]={0.5+15, 0};
};
class TAC_SELF_DIST {
    type="linear";
	source="user";
	sourceIndex=USERMFDV_TACSHIPY;
	sourceScale=1;
	min=-30;
	max= 30;
	minPos[]={0,0.5-(15*1.333)};
	maxPos[]={0,0.5+(15*1.333)};
};
class TAC_WP1_Dir {
    type="linear";
	source="user";
	sourceIndex=USERMFDV_WAYPOINT1X;
	sourceScale=1;
	min=-30;
	max= 30;
	minPos[]={0.0-15, 0};
	maxPos[]={0.0+15, 0};
};
class TAC_WP1_DIST {
    type="linear";
	source="user";
	sourceIndex=USERMFDV_WAYPOINT1Y;
	sourceScale=1;
	min=-30;
	max= 30;
	minPos[]={0,0.0-(15*1.333)};
	maxPos[]={0,0.0+(15*1.333)};
};

class TAC_WP2_Dir: TAC_WP1_Dir {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT2X;
};
class TAC_WP2_DIST: TAC_WP1_DIST {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT2Y;
};

class TAC_WP3_Dir: TAC_WP1_Dir {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT3X;
};
class TAC_WP3_DIST: TAC_WP1_DIST {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT3Y;
};

class TAC_WP4_Dir: TAC_WP1_Dir {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT4X;
};
class TAC_WP4_DIST: TAC_WP1_DIST {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT4Y;
};

class TAC_WP5_Dir: TAC_WP1_Dir {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT5X;
};
class TAC_WP5_DIST: TAC_WP1_DIST {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT5Y;
};

class TAC_WP6_Dir: TAC_WP1_Dir {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT6X;
};
class TAC_WP6_DIST: TAC_WP1_DIST {
	source="user";
	sourceIndex=USERMFDV_WAYPOINT6Y;
};
class TAC_TGP_Dir: TAC_WP1_Dir {
	source="user";
	sourceIndex=USERMFDV_TACFLIRX;
};
class TAC_TGP_DIST: TAC_WP1_DIST {
	source="user";
	sourceIndex=USERMFDV_TACFLIRY;
};
class TAC_JVMF_Dir: TAC_WP1_Dir {
	source="user";
	sourceIndex=USERMFDV_JVMF1;
};
class TAC_JVMF_DIST: TAC_WP1_DIST {
	source="user";
	sourceIndex=USERMFDV_JVMF2;
};
class BFT_CENTER
{
    type	= "fixed";
    pos[]	= {0.5,0.5};
};
class TAC_PCAS_IPBP_Dir: TAC_WP1_Dir {	sourceIndex=USERMFDV_VELOCITYX; };
class TAC_PCAS_IPBP_Dist: TAC_WP1_DIST {	sourceIndex=USERMFDV_VELOCITYY; };
class TAC_PCAS_TGT_Dir: TAC_WP1_Dir {	sourceIndex=USERMFDV_MFDSOI; };
class TAC_PCAS_TGT_Dist: TAC_WP1_DIST {	sourceIndex=USERMFDV_MFDTACZOOM; };
class TAC_PCAS_INGR_Dir: TAC_WP1_Dir {	sourceIndex=USERMFDV_FDIAS; };
class TAC_PCAS_INGR_Dist: TAC_WP1_DIST {	sourceIndex=USERMFDV_FDHDG; };

class TAC_PCAS_INGR_DirRel: TAC_WP1_Dir {
    center[] = {0,0};
    sourceIndex=USERMFDV_FDIAS;
};

class TAC_PCAS_FAH1_Dir: TAC_WP1_Dir {
    center[] = {0,0};
    sourceIndex=USERMFDV_JVMF1;
};
class TAC_PCAS_FAH2_Dir: TAC_WP1_Dir {
    center[] = {0,0};
    sourceIndex=USERMFDV_JVMF2;
};

class TAC_PCAS_EGR_Dir: TAC_WP1_Dir {	sourceIndex=USERMFDV_ENG2NG; };

class TAC_PCAS_FIXED_LINE
{
    type	= "fixed";
    pos[]	= {0,0.25};
};

class TAC_PCAS_OFFCENTER
{
    type	= "fixed";
    pos[]	= {-0.5,-0.5};
};
class TAC_CURSOR_X {
    type="linear";
	source="user";
	sourceIndex=USERMFDV_TACCURSORX;
	sourceScale=1;
	min=0;
	max=1;
	minPos[]={0,0};
	maxPos[]={1,0};
};
class TAC_CURSOR_Y {
    type="linear";
	source="user";
	sourceIndex=USERMFDV_TACCURSORY;
	sourceScale=1;
	min=0;
	max=1;
	minPos[]={0,0};
	maxPos[]={0,1};
};
