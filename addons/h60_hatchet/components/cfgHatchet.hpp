// Macros for the interaction points.
#ifndef BTN_RADIUS_SWITCH
#define BTN_RADIUS_SWITCH 0.015
#endif
#ifndef SIMPLE_SWITCH
#define SIMPLE_SWITCH(CLASS,POSITION,LABEL,ANIMATION,OFFSTATE,ONSTATE,ANIMEND) \
  class CLASS { \
    positionType="static"; \
    position=POSITION; \
    label=LABEL; \
    radius=BTN_RADIUS_SWITCH; \
    animation=ANIMATION; \
    animSpeed=0; \
    animStates[] = {OFFSTATE, ONSTATE}; \
    animLabels[] = {"OFF", "ON"}; \
    animEnd=ANIMEND; \
    clickSound="hct_Switch_Sound_3"; \
  };
#endif
