#ifndef FMS_BTN_STR_
#define FMS_BTN_STR_(x) #x
#endif
#ifndef FMS_BTN_STR
#define FMS_BTN_STR(x) FMS_BTN_STR_(x)
#endif
#ifndef FMS_BTN
#define FMS_BTN(BTN_VAL,LABEL) \
  class BTN_VAL { \
    positionType="static"; \
    position= FMS_BTN_STR(BTN_VAL); \
    label=LABEL; \
    radius=0.025; \
    clickSound="hct_Switch_Sound_2";
#endif

class menu {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_MENU);
  // THE BUTTON UP CODE CAUSES LIVELOADING THIS CONFIG TO CRASH ARMA
  FMS_BTN(FMS_1,"Checklists")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_LISTS_MENU)], true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_2,"Navigation System")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_WAYPOINT)], true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_3,"Fuel Data")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_PERFORMANCE)], true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_4,"Mission Systems")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MSN)], true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  //FMS_BTN(FMS_4,"Weapon Systems","") buttonUp=""; };
};

class checklists {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_LISTS_MENU);
  FMS_BTN(FMS_6,"Startup Checklist")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_LISTS_STARTUP_1)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_7,"Shutdown Checklist")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_LISTS_SHUTDOWN_1)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_10,"Main Menu")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MENU)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class startup_1 {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_LISTS_STARTUP_1);
  FMS_BTN(FMS_5,"Engine startup")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_LISTS_STARTUP_2)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_10,"Checklists")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_LISTS_MENU)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class startup_2 {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_LISTS_STARTUP_2);
  FMS_BTN(FMS_10,"Checklists")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_LISTS_STARTUP_1)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class shutdown_1 {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_LISTS_SHUTDOWN_1);
  FMS_BTN(FMS_5,"Power down")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_LISTS_SHUTDOWN_2)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_10,"Checklists")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_LISTS_MENU)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class shutdown_2 {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_LISTS_SHUTDOWN_2);
  FMS_BTN(FMS_10,"Checklists")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_LISTS_SHUTDOWN_1)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class nav {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_NAV_WAYPOINT);
  FMS_BTN(FMS_1,"Next Waypoint") buttonUp="[vehicle player,""cycle"", 1] call hct_h60_fms_fnc_interaction_waypoint;"; };
  FMS_BTN(FMS_2,"Previous waypoint") buttonUp="[vehicle player,""cycle"", -1] call hct_h60_fms_fnc_interaction_waypoint;"; };
  FMS_BTN(FMS_3,"Delete Waypoint") buttonUp="[player] call hct_h60_fms_fnc_deleteWaypoint;"; };
  FMS_BTN(FMS_4,"Location Stores")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_LIST)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_5,"Microdagr Import")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_IMPORT)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_9,"Send WP") buttonUp="[vehicle player,""send""] call hct_h60_fms_fnc_interaction_waypoint;"; };
  FMS_BTN(FMS_10,"Main Menu")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MENU)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class nav_import {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_NAV_IMPORT);
  FMS_BTN(FMS_5,"Microdagr Import")
    buttonUp= QUOTE([ARR_3(vehicle player,QUOTE(QUOTE(import)),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_WAYPOINT)])] call hct_h60_fms_fnc_interaction_waypoint);
  };
  FMS_BTN(FMS_10,"Navigation System")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_WAYPOINT)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_9,"Toggle Auto-Next")
    buttonUp= "vehicle player setVariable [""hct_h60_fms_import_autoCycle"", !(vehicle player getVariable [""hct_h60_fms_import_autoCycle"",false])];";
  };
};

class nav_location_stores {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_LIST);
  FMS_BTN(FMS_1,"Prev Page") buttonUp="fms_locations_page_index = fms_locations_page_index - 1;[vehicle player] call hct_h60_fms_fnc_perSecond;"; };
  FMS_BTN(FMS_2,"Next Page") buttonUp="fms_locations_page_index = fms_locations_page_index + 1;[vehicle player] call hct_h60_fms_fnc_perSecond;"; };
  FMS_BTN(FMS_6,"View") buttonUp=QUOTE([ARR_4(vehicle player,QUOTE(QUOTE(location)),0,[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_SEL)])] call hct_h60_fms_fnc_interaction_waypoint); };
  FMS_BTN(FMS_7,"View") buttonUp=QUOTE([ARR_4(vehicle player,QUOTE(QUOTE(location)),1,[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_SEL)])] call hct_h60_fms_fnc_interaction_waypoint); };
  FMS_BTN(FMS_8,"View") buttonUp=QUOTE([ARR_4(vehicle player,QUOTE(QUOTE(location)),2,[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_SEL)])] call hct_h60_fms_fnc_interaction_waypoint); };
  FMS_BTN(FMS_9,"View") buttonUp=QUOTE([ARR_4(vehicle player,QUOTE(QUOTE(location)),3,[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_SEL)])] call hct_h60_fms_fnc_interaction_waypoint); };
  FMS_BTN(FMS_10,"Navigation System")
      buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_WAYPOINT)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};
class nav_location_sel {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_SEL);
  FMS_BTN(FMS_4,"Add to waypoints") buttonUp=QUOTE([ARR_4(vehicle player,QUOTE(QUOTE(store_save_waypoint)),nil,[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_WAYPOINT)])] call hct_h60_fms_fnc_interaction_waypoint); };
  FMS_BTN(FMS_10,"Location Stores")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_LIST)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class performance {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_PERFORMANCE);
  FMS_BTN(FMS_10,"Main Menu")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MENU)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_1,"Move Probe") buttonUp=QUOTE([vehicle player] call hct_h60_aar_fnc_probe); };
};

class MSN {
  condition= USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_MSN);
  class eos { // none fitted: no page to open
    condition= "_this call hct_h60_flir_fnc_isInstalled";
    FMS_BTN(FMS_1,"EOS Control")
      buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_FLIR)],true)] call hct_h60_fms_fnc_interaction_pageChange);
    };
  };
  FMS_BTN(FMS_2,"Weapons Systems")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_WPN)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_7,"CMWS")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_CMWS)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_6,"NVG-HUD")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_HUD)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_10,"Main Menu")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MENU)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class cmws {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_CMWS);
  FMS_BTN(FMS_7,"Dispenser Safe/Arm")
    buttonUp = "[_this select 0, 'CMWS_ARM'] call hct_h60_weapons_fnc_interaction;";
  };
  FMS_BTN(FMS_2,"Auto/Bypass")
    buttonUp = "[_this select 0, 'CMWS_MODE'] call hct_h60_weapons_fnc_interaction;";
  };
  FMS_BTN(FMS_5,"Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MSN)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class wpn {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_WPN);
  FMS_BTN(FMS_2,"Master Arm")
    buttonUp= "call hct_h60_weapons_fnc_keyMasterArm;";
  };
  FMS_BTN(FMS_10,"Weight On Wheels Override") // L5: on L4 it crowded the left minigun's key
    buttonUp= "[_this select 0, 'WOW_OVRD'] call hct_h60_weapons_fnc_interaction;";
  };
  class rockets { // NOT INST: no page to open
    condition=USERVAL_GT(USERMFDV_WPN_ROCKETS,0);
    FMS_BTN(FMS_6,"Rockets")
      buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_WPN_ROCKETS)],true)] call hct_h60_fms_fnc_interaction_pageChange);
    };
  };
  class gun { // NOT INST: no page to open
    condition=USERVAL_GT(USERMFDV_WPN_GUN,0);
    FMS_BTN(FMS_7,"30MM")
      buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_WPN_GUN)],true)] call hct_h60_fms_fnc_interaction_pageChange);
    };
  };
  class miniL { // NOT INST: no page to open
    condition=USERVAL_GT(USERMFDV_WPN_MINIL,0);
    FMS_BTN(FMS_8,"Left Minigun")
      buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_WPN_MINIL)],true)] call hct_h60_fms_fnc_interaction_pageChange);
    };
  };
  class hellfire { // NOT INST: no page to open
    condition=USERVAL_GT(USERMFDV_WPN_HELLFIRE,0);
    FMS_BTN(FMS_1,"Hellfire")
      buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_WPN_HELLFIRE)],true)] call hct_h60_fms_fnc_interaction_pageChange);
    };
  };
  class miniR { // NOT INST: no page to open
    condition=USERVAL_GT(USERMFDV_WPN_MINIR,0);
    FMS_BTN(FMS_3,"Right Minigun")
      buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_WPN_MINIR)],true)] call hct_h60_fms_fnc_interaction_pageChange);
    };
  };
  FMS_BTN(FMS_5,"Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MSN)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

// The page behind each weapon
#define FMS_WPN_PAGE(CLASS,PAGE,TOGGLE) \
class CLASS { \
  condition=USERVAL_EQ(FMS_PAGE_INDEX,PAGE); \
  FMS_BTN(FMS_6,"Safe / Arm") \
    buttonUp= TOGGLE; \
  }; \
  FMS_BTN(FMS_5,"Return") \
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_WPN)],true)] call hct_h60_fms_fnc_interaction_pageChange); \
  }; \
}
FMS_WPN_PAGE(wpn_ROCKETS,FMS_PAGE_WPN_ROCKETS,"[_this select 0, 'ROCKETS'] call hct_h60_weapons_fnc_toggleArm;");
FMS_WPN_PAGE(wpn_GUN,FMS_PAGE_WPN_GUN,"[_this select 0, 'GUN'] call hct_h60_weapons_fnc_toggleArm;");
FMS_WPN_PAGE(wpn_HELLFIRE,FMS_PAGE_WPN_HELLFIRE,"[_this select 0, 'HELLFIRE'] call hct_h60_weapons_fnc_toggleArm;");
FMS_WPN_PAGE(wpn_MINIL,FMS_PAGE_WPN_MINIL,"[_this select 0, 'MINI'] call hct_h60_weapons_fnc_toggleArm;");
FMS_WPN_PAGE(wpn_MINIR,FMS_PAGE_WPN_MINIR,"[_this select 0, 'MINI'] call hct_h60_weapons_fnc_toggleArm;");
#undef FMS_WPN_PAGE
class wpn_ROCKETS_mode {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_WPN_ROCKETS);
  FMS_BTN(FMS_9,"Single")
    buttonUp= "[_this select 0, 'RKT_MODE', 'Single'] call hct_h60_weapons_fnc_interaction;";
  };
  FMS_BTN(FMS_4,"Ripple")
    buttonUp= "[_this select 0, 'RKT_MODE', 'Burst'] call hct_h60_weapons_fnc_interaction;";
  };
};

class FLIR {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_FLIR);
  FMS_BTN(FMS_6,"EOS On/Standby")
    buttonUp = "[_this select 0, 'EOS_POWER'] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_2,"Scan Control")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_EOS_SCAN)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_3,"Laser Control")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_EOS_LASER)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_4,"Point Control")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_EOS_POINT)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_5,"Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MSN)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class eos_laser {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_EOS_LASER);
  FMS_BTN(FMS_6,"Laser Master Arm")
    buttonUp = "[_this select 0, 'LASER_ARM'] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_7,"LRF/D On/Off")
    buttonUp = "[_this select 0, 'LASER_ON'] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_10,"Laser Codes")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_EOS_CODES)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_5,"Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_FLIR)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class eos_codes {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_EOS_CODES);
  FMS_BTN(FMS_6,"DSG1 Select / Code")
    buttonUp = "[_this select 0, 'DSG', 0] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_7,"DSG2 Select / Code")
    buttonUp = "[_this select 0, 'DSG', 1] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_1,"LST Code")
    buttonUp = "[_this select 0, 'LST_CODE'] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_5,"Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_EOS_LASER)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class eos_point {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_EOS_POINT);
  class fpln { // no waypoint: nothing to point at
    condition = "(['FPLN'] call hct_h60_fms_fnc_getNavPoint) isNotEqualTo []";
    FMS_BTN(FMS_8,"Point EOS: Flight Plan")
      buttonUp = "[_this select 0, 'POINT', 'FPLN'] call hct_h60_flir_fnc_interaction;";
    };
  };
  class tgt { // no map mark: nothing to point at
    condition = "(['TGT'] call hct_h60_fms_fnc_getNavPoint) isNotEqualTo []";
    FMS_BTN(FMS_3,"Point EOS: Map Mark")
      buttonUp = "[_this select 0, 'POINT', 'TGT'] call hct_h60_flir_fnc_interaction;";
    };
  };
  FMS_BTN(FMS_9,"Point EOS: Manual")
    buttonUp = "[_this select 0, 'POINT_MAN'] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_5,"Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_FLIR)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class eos_scan {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_EOS_SCAN);
  FMS_BTN(FMS_1,"Scan Rate")
    buttonUp = "[_this select 0, 'SCAN_RATE'] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_2,"Scan Width")
    buttonUp = "[_this select 0, 'SCAN_WIDTH'] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_3,"Scan Mode")
    buttonUp = "[_this select 0, 'SCAN_MODE'] call hct_h60_flir_fnc_interaction;";
  };
  FMS_BTN(FMS_5,"Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_FLIR)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class hud {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_HUD);
  FMS_BTN(FMS_6,"OFF")
    buttonUp = "[-1] call hct_h60_anvishud_fnc_toggleHud;";
  };
  FMS_BTN(FMS_7,"IMPERIAL ON")
    buttonUp = "[1] call hct_h60_anvishud_fnc_toggleHud;";
  };
  FMS_BTN(FMS_2,"METRIC ON")
    buttonUp = "[3] call hct_h60_anvishud_fnc_toggleHud;";
  };
  FMS_BTN(FMS_4,"BRT")
    buttonUp = QUOTE([ARR_2((_this select 0),1)] call hct_h60_anvishud_fnc_changeBrightness);
  };
  FMS_BTN(FMS_9,"DIM")
    buttonUp = QUOTE([ARR_2((_this select 0),-1)] call hct_h60_anvishud_fnc_changeBrightness);
  };
  FMS_BTN(FMS_5,"Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MSN)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class menu_comm_acre {
  condition = QUOTE((((getUserMFDValue _this) select FMS_PAGE_INDEX) == FMS_PAGE_MENU) && (isClass (configFile >> ""cfgPatches"" >> ""acre_main"")));
  FMS_BTN(FMS_6,"Radio Page")
    buttonUp=QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_ACRE)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
};

class COMM_ACRE {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_COMM_ACRE);
  FMS_BTN(FMS_10, "Main Menu")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_MENU)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  /*FMS_BTN(FMS_5, "Initialize")
    buttonUp= [(_this select 0)] call hct_h60_acre_fnc_initComms;
  };*/
  FMS_BTN(FMS_6, "Radio 1 Settings")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE)], true)] call hct_h60_fms_fnc_interaction_pageChange; fms_radio_index = 0; [vehicle player] call hct_h60_fms_fnc_perSecond;);
  };
  FMS_BTN(FMS_7, "Radio 2 Settings")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE)], true)] call hct_h60_fms_fnc_interaction_pageChange; fms_radio_index = 1; [vehicle player] call hct_h60_fms_fnc_perSecond;);
  };
  FMS_BTN(FMS_8, "Radio 3 Settings")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE)], true)] call hct_h60_fms_fnc_interaction_pageChange; fms_radio_index = 2; [vehicle player] call hct_h60_fms_fnc_perSecond;);
  };
  FMS_BTN(FMS_9, "Radio 4 Settings")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE)], true)] call hct_h60_fms_fnc_interaction_pageChange; fms_radio_index = 3; [vehicle player] call hct_h60_fms_fnc_perSecond;);
  };
};

class COMM_INFO_ACRE {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE);
  FMS_BTN(FMS_10, "Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_ACRE)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_1, "Preset Selection")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_PRESETS_ACRE)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_5, "On/Off")
    buttonUp= QUOTE([ARR_2((_this select 0),fms_radio_index)] call hct_h60_acre_fnc_radioStatusUpdate);
  };
  FMS_BTN(FMS_6, "Channel Up")
    buttonUp= "[(_this select 0),fms_radio_index, 1] call hct_h60_acre_fnc_cycleRadioChannel; [vehicle player] call hct_h60_fms_fnc_perSecond;";
  };
  FMS_BTN(FMS_7, "Channel Down")
    buttonUp= "[(_this select 0),fms_radio_index, -1] call hct_h60_acre_fnc_cycleRadioChannel; [vehicle player] call hct_h60_fms_fnc_perSecond;";
  };
  FMS_BTN(FMS_8, "Spatial Next")
    buttonUp= "[(_this select 0),fms_radio_index, 1] call hct_h60_acre_fnc_cycleSpatial; [vehicle player] call hct_h60_fms_fnc_perSecond;";
  };
  FMS_BTN(FMS_9, "Spatial Prev")
    buttonUp= "[(_this select 0),fms_radio_index, -1] call hct_h60_acre_fnc_cycleSpatial; [vehicle player] call hct_h60_fms_fnc_perSecond;";
  };
};

class COMM_PRESETS_ACRE {
  condition=USERVAL_EQ(FMS_PAGE_INDEX,FMS_PAGE_COMM_PRESETS_ACRE);
  FMS_BTN(FMS_10, "Return")
    buttonUp= QUOTE([ARR_3((_this select 0),[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE)],true)] call hct_h60_fms_fnc_interaction_pageChange);
  };
  FMS_BTN(FMS_1,"Prev Page") buttonUp="fms_comm_presets_page_index = fms_comm_presets_page_index - 1;[vehicle player] call hct_h60_fms_fnc_perSecond;"; };
  FMS_BTN(FMS_2,"Next Page") buttonUp="fms_comm_presets_page_index = fms_comm_presets_page_index + 1;[vehicle player] call hct_h60_fms_fnc_perSecond;"; };
  FMS_BTN(FMS_6,"Set to Preset") buttonUp=QUOTE([ARR_4((_this select 0),fms_radio_index,1,[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE)])] call hct_h60_acre_fnc_fmsSetPreset);};
  FMS_BTN(FMS_7,"Set to Preset") buttonUp=QUOTE([ARR_4((_this select 0),fms_radio_index,2,[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE)])] call hct_h60_acre_fnc_fmsSetPreset);};
  FMS_BTN(FMS_8,"Set to Preset") buttonUp=QUOTE([ARR_4((_this select 0),fms_radio_index,3,[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE)])] call hct_h60_acre_fnc_fmsSetPreset);};
  FMS_BTN(FMS_9,"Set to Preset") buttonUp=QUOTE([ARR_4((_this select 0),fms_radio_index,4,[ARR_2(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE)])] call hct_h60_acre_fnc_fmsSetPreset);};
};
