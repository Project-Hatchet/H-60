// Flight director panel, panel light knobs, wipers, Move To Cabin.
class misc {
  class b_ap_ralt_L {
    positionType="static";
    position="ap_fdL_1";
    label="RALT Hold";
    radius=BTN_RADIUS_SWITCH;
    clickSound="hct_Switch_Sound";
    buttonUp="[(_this # 0), ""bmkhs_fdRalt"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // ralt
  class b_ap_ralt_R: b_ap_ralt_L {
    position="ap_fdR_1";
  }; // ralt
  class b_ap_altp_L: b_ap_ralt_L {
    position="ap_fdL_2";
    label="ALTP Mode";
    buttonUp="[(_this # 0), ""bmkhs_fdAltp"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // altp
  class b_ap_altp_R: b_ap_altp_L {
    position="ap_fdR_2";
  }; // altp
  class b_ap_alt_L: b_ap_ralt_L {
    position="ap_fdL_3";
    label="ALT Hold";
    buttonUp="[(_this # 0), ""bmkhs_fdAlt"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // alt
  class b_ap_alt_R: b_ap_alt_L {
    position="ap_fdR_3";
  }; // alt
  class b_ap_ias_L: b_ap_ralt_L {
    position="ap_fdL_4";
    label="IAS Hold";
    buttonUp="[(_this # 0), ""bmkhs_fdIas"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // IAS
  class b_ap_ias_R: b_ap_ias_L {
    position="ap_fdR_4";
  }; // IAS
  class b_ap_hdg_L: b_ap_ralt_L {
    position="ap_fdL_5";
    label="HDG Hold";
    buttonUp="[(_this # 0), ""bmkhs_fdHdg"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // HDG
  class b_ap_hdg_R: b_ap_hdg_L {
    position="ap_fdR_5";
  }; // HDG
  class b_ap_fms_L: b_ap_ralt_L {
    position="ap_fdL_fms";
    label="FMS Couple";
    buttonUp="[(_this # 0), ""bmkhs_fdNav"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // HDG
  class b_ap_fms_R: b_ap_fms_L {
    position="ap_fdR_fms";
  }; // HDG
  class b_ap_hvr_L: b_ap_ralt_L {
    position="ap_fdL_hvr";
    label="Hover Hold";
    buttonUp="[(_this # 0), ""bmkhs_fdHvr"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // HDG
  class b_ap_hvr_R: b_ap_hvr_L {
    position="ap_fdR_hvr";
  }; // HDG
  class Knob_LightUpperConsole {
    positionType="static";
    position="knob_lights_uprcsl";
    label="Upper Console Light";
    radius=0.025;
    animation="Knob_LightUpperConsole";
    scrollIncrement = 0.2;
    dragRange = 0.2;
    looping = 0;
    animLimits[] = {0, 1};
    dragStart="";
    dragging="(_this # 0) setObjectMaterialGlobal[0,format [""\z\vtx\addons\UH60\Data\Cockpit\Emmisive\Emmisive_%1.rvmat"",round(((_this # 0) animationPhase ""Knob_LightUpperConsole"")*10)]]";
    dragStop="(_this # 0) setObjectMaterialGlobal[0,format [""\z\vtx\addons\UH60\Data\Cockpit\Emmisive\Emmisive_%1.rvmat"",round(((_this # 0) animationPhase ""Knob_LightUpperConsole"")*10)]]";
  }; // Knob_LightUpperConsole
  class Knob_LightLowerConsole: Knob_LightUpperConsole {
    position="knob_lights_lwrcsl";
    label="Lower Console Light";
    animation="Knob_LightLowerConsole";
    dragStart="";
    dragging="(_this # 0) setObjectMaterialGlobal[2,format [""\z\vtx\addons\UH60\Data\Cockpit\Emmisive\Emmisive_%1.rvmat"",round(((_this # 0) animationPhase ""Knob_LightLowerConsole"")*10)]]";
    dragStop="(_this # 0) setObjectMaterialGlobal[2,format [""\z\vtx\addons\UH60\Data\Cockpit\Emmisive\Emmisive_%1.rvmat"",round(((_this # 0) animationPhase ""Knob_LightLowerConsole"")*10)]]";
  }; // Knob_LightLowerConsole
  class Knob_LightInstPanel: Knob_LightUpperConsole {
    position="knob_lights_instpnl";
    label="Instrument Panel Light";
    animation="Knob_LightInstPanel";
    dragStart="";
    dragging="(_this # 0) setObjectMaterialGlobal[1,format [""\z\vtx\addons\UH60\Data\Cockpit\Emmisive\Emmisive_%1.rvmat"",round(((_this # 0) animationPhase ""Knob_LightInstPanel"")*10)]]";
    dragStop="(_this # 0) setObjectMaterialGlobal[1,format [""\z\vtx\addons\UH60\Data\Cockpit\Emmisive\Emmisive_%1.rvmat"",round(((_this # 0) animationPhase ""Knob_LightInstPanel"")*10)]]";
  }; // Knob_LightInstPanel
    //FlightDirectorControls
  class KnobFDRight_RALT: Knob_LightUpperConsole {
    position="knob_fdR_1";
    label="RALT Select";
    scrollIncrement = 0.1;
    animLimits[] = {0, 10};
    dragRange = 0.5*5;
    animation="FD_1_ROT";
    looping = 1;
    dragStart="";
    dragging="[(_this # 0), ""ralt""] call hct_h60_helisim_fnc_fdKnob;";
    dragStop="[(_this # 0), ""ralt""] call hct_h60_helisim_fnc_fdKnob;";
    buttonUp="[(_this # 0), ""bmkhs_fdRaltSync"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // KnobFDRight_RALT
  class KnobFDLeft_RALT: KnobFDRight_RALT {position="knob_fdL_1";};// KnobFDLeft_RALT
  class KnobFDRight_ALTP: KnobFDRight_RALT {
    position="knob_fdR_2";
    animLimits[] = {0, 20};
    dragRange = 0.5*10;
    label="ALTP Select";
    animation="FD_2_ROT";
    dragging="[(_this # 0), ""altp""] call hct_h60_helisim_fnc_fdKnob;";
    dragStop="[(_this # 0), ""altp""] call hct_h60_helisim_fnc_fdKnob;";
    buttonUp="[(_this # 0), ""bmkhs_fdAltpSync"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // KnobFDRight_ALTP
  class KnobFDLeft_ALTP: KnobFDRight_ALTP {position="knob_fdL_2";};// KnobFDLeft_ALTP
  class KnobFDRight_ALT: KnobFDRight_RALT {
    position="knob_fdR_3";
    animLimits[] = {0, 20};
    dragRange = 0.5*10;
    label="ALT Select";
    animation="FD_3_ROT";
    dragging="[(_this # 0), ""alt""] call hct_h60_helisim_fnc_fdKnob;";
    dragStop="[(_this # 0), ""alt""] call hct_h60_helisim_fnc_fdKnob;";
    buttonUp="[(_this # 0), ""bmkhs_fdAltSync"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // KnobFDRight_ALT
  class KnobFDLeft_ALT: KnobFDRight_ALT {position="knob_fdL_3";};// KnobFDLeft_ALT
  class KnobFDRight_IAS: KnobFDRight_RALT {
    position="knob_fdR_4";
    animLimits[] = {0, 2};
    dragRange = 0.5*0.65;
    label="IAS Select";
    animation="FD_4_ROT";
    dragging="[(_this # 0), ""ias""] call hct_h60_helisim_fnc_fdKnob;";
    dragStop="[(_this # 0), ""ias""] call hct_h60_helisim_fnc_fdKnob;";
    buttonUp="[(_this # 0), ""bmkhs_fdIasSync"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // KnobFDRight_IAS
  class KnobFDLeft_IAS: KnobFDRight_IAS {position="knob_fdL_4";};// KnobFDLeft_IAS
  class KnobFDRight_HDG: KnobFDRight_RALT {
    position="knob_fdR_5";
    animLimits[] = {-1, 11};
    scrollIncrement = 1/7.2;
    dragRange = 0.5*9;
    label="HDG Select";
    animation="FD_5_ROT";
    dragging="[(_this # 0), ""hdg""] call hct_h60_helisim_fnc_fdKnob;";
    dragStop="[(_this # 0), ""hdg""] call hct_h60_helisim_fnc_fdKnob;";
    buttonUp="[(_this # 0), ""bmkhs_fdHdgSync"", true] call hct_h60_helisim_fnc_fmcInput;";
  }; // KnobFDRight_IAS
  class KnobFDLeft_HDG: KnobFDRight_HDG {position="knob_fdL_5";};// KnobFDLeft_HDG
  class Wipers {
    positionType="static";
    position="axis_knob_wiper";
    label="Wipers";
    radius=BTN_RADIUS_SWITCH;
    animation="Wipers";
    animSpeed=0;
    animStates[] = {0, 1};
    animLabels[] = {"OFF", "ON"};
    animEnd="";
    clickSound="hct_Switch_Sound_3";
  }; // Wipers
  class toCabin {
    condition = "hct_vehicle call hct_h60_misc_fnc_canMoveToCabin";
    positionType = "coordinates";
    position[] = POS_MOVE_CABIN_COCKPIT;
    label = "Move To Cabin";
    radius = 0.1;
    buttonDown = "call hct_h60_misc_fnc_moveToCabin";
  }; // toCabin
}; // misc
