
// SRC
#ifndef TEXT_LEFT_SCALED_SRC
#define TEXT_LEFT_SCALED_SRC(CLASS,X,Y,SCALE) \
	class CLASS { \
		type = "text"; \
		align = "right"; \
		scale = 1; \
		pos[] = {{X, Y}, 1}; \
		right[] = {{X + (SCALE*1), Y}, 1}; \
		down[] = {{X, Y + SCALE}, 1};
#endif

#ifndef TEXT_MID_SCALED_SRC
#define TEXT_MID_SCALED_SRC(CLASS,X,Y,SCALE) \
	class CLASS { \
		type = "text"; \
		align = "center"; \
		scale = 1; \
		pos[] = {{X, Y}, 1}; \
		right[] = {{X + (SCALE*1), Y}, 1}; \
		down[] = {{X, Y + SCALE}, 1};
#endif

#ifndef TEXT_RIGHT_SCALED_SRC
#define TEXT_RIGHT_SCALED_SRC(CLASS,X,Y,SCALE) \
	class CLASS { \
		type = "text"; \
		align = "left"; \
		scale = 1; \
		pos[] = {{X, Y}, 1}; \
		right[] = {{X + (SCALE*1), Y}, 1}; \
		down[] = {{X, Y + SCALE}, 1};
#endif

// USERTEXT
#ifndef TEXT_LEFT_SCALED_USERTEXT
#define TEXT_LEFT_SCALED_USERTEXT(CLASS,X,Y,IDX,SCALE) \
	TEXT_LEFT_SCALED_SRC(CLASS,X,Y,SCALE) \
		source = "userText"; \
        sourceIndex = IDX; \
        sourceScale = 1; \
		text = ""; \
	};
#endif

#ifndef TEXT_MID_SCALED_USERTEXT
#define TEXT_MID_SCALED_USERTEXT(CLASS,X,Y,IDX,SCALE) \
	TEXT_MID_SCALED_SRC(CLASS,X,Y,SCALE) \
		source = "userText"; \
        sourceIndex = IDX; \
        sourceScale = 1; \
		text = ""; \
	};
#endif

#ifndef TEXT_RIGHT_SCALED_USERTEXT
#define TEXT_RIGHT_SCALED_USERTEXT(CLASS,X,Y,IDX,SCALE) \
	TEXT_RIGHT_SCALED_SRC(CLASS,X,Y,SCALE) \
		source = "userText"; \
        sourceIndex = IDX; \
        sourceScale = 1; \
		text = ""; \
	};
#endif

// STATIC
#ifndef TEXT_RIGHT_SCALED
#define TEXT_RIGHT_SCALED(CLASS,X,Y,TEXT,SCALE) \
	TEXT_RIGHT_SCALED_SRC(CLASS,X,Y,SCALE) \
		source = "static"; \
		text = TEXT; \
	};
#endif


#ifndef TEXT_MID_SCALED
#define TEXT_MID_SCALED(CLASS,X,Y,TEXT,SCALE) \
	TEXT_MID_SCALED_SRC(CLASS,X,Y,SCALE) \
		source = "static"; \
		text = TEXT; \
	};
#endif

#ifndef TEXT_LEFT_SCALED
#define TEXT_LEFT_SCALED(CLASS,X,Y,TEXT,SCALE) \
	TEXT_LEFT_SCALED_SRC(CLASS,X,Y,SCALE) \
		source = "static"; \
		text = TEXT; \
	};
#endif

// SOURCE
#ifndef TEXT_LEFT_SCALED_SOURCE
#define TEXT_LEFT_SCALED_SOURCE(CLASS,X,Y,SCALE,SOURCE,SOURCEINDEX,SOURCESCALE,DECIMALS) \
	TEXT_LEFT_SCALED_SRC(CLASS,X,Y,SCALE) \
		source = SOURCE; \
        sourceIndex = SOURCEINDEX; \
		sourceScale = SOURCESCALE; \
        sourcePrecision = DECIMALS; \
	};
#endif

#ifndef TEXT_MID_SCALED_SOURCE
#define TEXT_MID_SCALED_SOURCE(CLASS,X,Y,SCALE,SOURCE,SOURCEINDEX,SOURCESCALE,DECIMALS) \
	TEXT_MID_SCALED_SRC(CLASS,X,Y,SCALE) \
		source = SOURCE; \
        sourceIndex = SOURCEINDEX; \
		sourceScale = SOURCESCALE; \
        sourcePrecision = DECIMALS; \
	};
#endif


#ifndef TEXT_RIGHT_SCALED_SOURCE
#define TEXT_RIGHT_SCALED_SOURCE(CLASS,X,Y,SCALE,SOURCE,SOURCEINDEX,SOURCESCALE,DECIMALS) \
	TEXT_RIGHT_SCALED_SRC(CLASS,X,Y,SCALE) \
		source = SOURCE; \
        sourceIndex = SOURCEINDEX; \
		sourceScale = SOURCESCALE; \
        sourcePrecision = DECIMALS; \
	};
#endif


// pitch

#ifndef PITCH_BASE
#define PITCH_BASE(X1,X2,Y1,Y2) \
    class Level0 \
    { \
        pos0[] = {X1, Y1}; \
        pos10[] = {X2, Y2}; \
        type = "horizon"; \
        angle = 0; \
    };
#endif

#ifndef PITCH_LEVEL
#define PITCH_LEVEL(CNAME,ANG) \
    class CNAME##_pos: Level0 {angle=ANG;}; \
    class CNAME##_neg: Level0 {angle=-ANG;};
#endif

// angles


// Trig point macros ship as expression STRINGS the engine evaluates at runtime (SQF rules:
// degrees, function before multiply). CfgConvert always stored them that way; HEMTT would
// otherwise evaluate them at build time with radians and the wrong precedence (WP3 finding).
// _EXPR variants stay bare for composition inside a QUOTE().
#ifndef ANGLEX_EXPR
#define ANGLEX_EXPR(DEG,RADIUS) (sin DEG * (RADIUS))
#endif
#ifndef ANGLEX
#define ANGLEX(DEG,RADIUS) QUOTE(ANGLEX_EXPR(DEG,RADIUS))
#endif
#ifndef ANGLEY_EXPR
#define ANGLEY_EXPR(DEG,RADIUS) (cos DEG * (RADIUS))
#endif
#ifndef ANGLEY
#define ANGLEY(DEG,RADIUS) QUOTE(ANGLEY_EXPR(DEG,RADIUS))
#endif
#ifndef ANGLE
#define ANGLE(DEG,RADIUS) {ANGLEX(DEG,RADIUS), ANGLEY(DEG,RADIUS)}
#endif

#ifndef MPS_TO_KMH
#define MPS_TO_KMH 3.6
#endif
#ifndef MPS_TO_KTS
#define MPS_TO_KTS 1.94384
#endif

#ifndef M_TO_NM
#define M_TO_NM 0.000539957
#endif
#ifndef M_TO_KM
#define M_TO_KM 0.001
#endif

#ifndef M_TO_FT
#define M_TO_FT 3.28084
#endif
#ifndef M_TO_M
#define M_TO_M 1
#endif

#ifndef CIRCLE36
#define CIRCLE36(BONE,RADIUS) \
{BONE, ANGLE(000,RADIUS), 1}, \
{BONE, ANGLE(030,RADIUS), 1}, \
{BONE, ANGLE(060,RADIUS), 1}, \
{BONE, ANGLE(090,RADIUS), 1}, \
{BONE, ANGLE(120,RADIUS), 1}, \
{BONE, ANGLE(150,RADIUS), 1}, \
{BONE, ANGLE(180,RADIUS), 1}, \
{BONE, ANGLE(210,RADIUS), 1}, \
{BONE, ANGLE(240,RADIUS), 1}, \
{BONE, ANGLE(270,RADIUS), 1}, \
{BONE, ANGLE(300,RADIUS), 1}, \
{BONE, ANGLE(330,RADIUS), 1}, \
{BONE, ANGLE(360,RADIUS), 1}
#endif
