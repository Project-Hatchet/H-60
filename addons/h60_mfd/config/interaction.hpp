#ifndef MFD_BTN
#define MFD_BTN(BTN_VAL,LABEL) \
    class BTN_VAL { \
        positionType="static"; \
        position = QUOTE(BTN_VAL); \
        label=LABEL; \
        radius=0.025; \
        clickSound="hct_Switch_Sound_2";
#endif

// The bottom key of the left side, L6: the model has no point for it, so it is placed by
// its coordinates, MFD_19_POS of each screen (cfgVehicles.hpp)
#ifndef MFD_BTN_L6
#define MFD_BTN_L6(LABEL) \
    class MFD_19 { \
        positionType="coordinates"; \
        position[] = MFD_19_POS; \
        label=LABEL; \
        radius=0.025; \
        clickSound="hct_Switch_Sound_2";
#endif

#ifndef MAINPAGE
#define MAINPAGE(INDEX,VAL) QUOTE((((getUserMFDValue _this) select INDEX) > (VAL - 0.01)) && (((getUserMFDValue _this) select INDEX) < (VAL + 0.99)))
#endif

class mfd_any {
    MFD_BTN(MFD_13,QUOTE(JVMF))
        buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_JVMF, true)] call hct_h60_mfd_fnc_switchPage);
    };
    MFD_BTN(MFD_14,QUOTE(TAC))
        buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_TAC, true)] call hct_h60_mfd_fnc_switchPage);
    };
    MFD_BTN(MFD_16,QUOTE(EICAS))
        buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_EICAS, true)] call hct_h60_mfd_fnc_switchPage);
    };
    MFD_BTN(MFD_17,QUOTE(ND))
        buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_ND, true)] call hct_h60_mfd_fnc_switchPage);
    };
    MFD_BTN(MFD_18,QUOTE(PFD))
        buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_PFD, true)] call hct_h60_mfd_fnc_switchPage);
    };
};

class pfd {
    condition = MAINPAGE(MFD_PAGE_INDEX,MFD_PAGE_PFD);
    class SUBPAGE_HSI {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,PFD_MODE_HSI);
        MFD_BTN(MFD_15,QUOTE(Arc Display))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, PFD_MODE_ARC, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };
    class SUBPAGE_ARC {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,PFD_MODE_ARC);
        MFD_BTN(MFD_15,QUOTE(Hover Display))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, PFD_MODE_HVR, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };
    class SUBPAGE_HVR {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,PFD_MODE_HVR);
        MFD_BTN(MFD_15,QUOTE(HSI))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, PFD_MODE_HSI, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };
};

class eicas {
    condition= USERVAL_EQ(MFD_PAGE_INDEX,MFD_PAGE_EICAS);
    MFD_BTN(MFD_15,QUOTE(IVHMS)) buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_IVHMS, true)] call hct_h60_mfd_fnc_switchPage); };
    class COND_SHOW_CCFS {
        condition = QUOTE(SHOW_CCFS == 1);
        MFD_BTN(MFD_4,QUOTE(CCFS))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_CCFS_MENU, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };
    MFD_BTN(MFD_3,QUOTE(Test))
        // Fills every caution / advisory box while held. On release the cautions are forgotten,
        // so those still active come back as new
        buttonDown ="hct_h60_mfd_eicas_testing = true;[_this select 0, 2] call hct_h60_cas_fnc_testBoxes;";
        buttonUp   ="[_this select 0, 0] call hct_h60_cas_fnc_testBoxes;[_this select 0, false, true] call hct_h60_cas_fnc_setMasterCaution;hct_h60_mfd_eicas_testing = false;";
    };
    // The paging keys of the two lower boxes, L5/L6 and R5/R6: there only while the box has
    // more than one page
    class pageAdvisories {
        condition = USERVAL_GT(USERMFDV_BOXLLPAGING,0);
        MFD_BTN(MFD_20,QUOTE(Page Up)) buttonUp="[hct_vehicle,'LL',-1] call hct_h60_cas_fnc_pageBox;"; };
        MFD_BTN_L6(QUOTE(Page Down)) buttonUp="[hct_vehicle,'LL',1] call hct_h60_cas_fnc_pageBox;"; };
    };
    class pageCautions {
        condition = USERVAL_GT(USERMFDV_BOXLRPAGING,0);
        MFD_BTN(MFD_11,QUOTE(Page Up)) buttonUp="[hct_vehicle,'LR',-1] call hct_h60_cas_fnc_pageBox;"; };
        MFD_BTN(MFD_12,QUOTE(Page Down)) buttonUp="[hct_vehicle,'LR',1] call hct_h60_cas_fnc_pageBox;"; };
    };
};

class tac {
    condition = MAINPAGE(MFD_PAGE_INDEX,MFD_PAGE_TAC);
    MFD_BTN(MFD_15,QUOTE(FLIR)) buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_FLIR, true)] call hct_h60_mfd_fnc_switchPage); };
    MFD_BTN(MFD_4,QUOTE(Center mode)) buttonUp=QUOTE([ARR_2(hct_vehicle,USERMFDV_TAC_CENTER)] call hct_h60_mfd_fnc_cycleUserMFDValue;); };
    MFD_BTN(MFD_20,QUOTE(Zoom out)) buttonUp="[hct_vehicle,'zoom', -1] call hct_h60_mfd_fnc_interaction_tac;"; };
    MFD_BTN(MFD_21,QUOTE(Zoom in)) buttonUp="[hct_vehicle,'zoom', 1] call hct_h60_mfd_fnc_interaction_tac;"; };
    // MFD_BTN(MFD_24,QUOTE(Orientation)) buttonUp="[hct_vehicle,55] call hct_h60_mfd_fnc_cycleUserMFDValue;"; };
    class mainPage {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,MFD_PAGE_TAC);
        class RegularRightPanel {
            condition = USERVAL_EQ(USERMFDV_CAS,0);
            MFD_BTN(MFD_7,QUOTE(Map Mode))
                buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, TAC_MODE_MAPCONF, true)] call hct_h60_mfd_fnc_switchPage);
            };
            MFD_BTN(MFD_11,QUOTE(Map movement)) buttonUp=QUOTE([ARR_2(hct_vehicle,USERMFDV_TAC_MOVE)] call hct_h60_mfd_fnc_cycleUserMFDValue;); };
        };
        class CASOverlayOpen {
            condition = USERVAL_GT(USERMFDV_CAS,0);
            MFD_BTN(MFD_9,QUOTE(Hide CAS Display)) buttonUp="[hct_vehicle,'false', true] call hct_h60_cas_fnc_updateOverlayList;"; };
        };
    };

    class SUBPAGE_MAPCONF {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,TAC_MODE_MAPCONF);
        MFD_BTN(MFD_8,QUOTE(Topo))
            buttonUp = QUOTE([ARR_3((_this select 0),'topo',MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_tac_setMapTexture);
        };
        MFD_BTN(MFD_9,QUOTE(Sat))
            buttonUp = QUOTE([ARR_3((_this select 0),'sat',MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_tac_setMapTexture);
        };
        MFD_BTN(MFD_10,QUOTE(Custom))
            buttonUp = QUOTE([ARR_3((_this select 0),'cust',MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_tac_setMapTexture);
        };
        MFD_BTN(MFD_11,QUOTE(Off))
            buttonUp = QUOTE([ARR_3((_this select 0),'off',MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_tac_setMapTexture);
        };
        MFD_BTN(MFD_12,QUOTE(Return))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_TAC, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };
};

class jvmf {
    condition= USERVAL_EQ(MFD_PAGE_INDEX,MFD_PAGE_JVMF);
    MFD_BTN(MFD_20,QUOTE(Del Message)) buttonUp="[hct_vehicle] call hct_h60_jvmf_fnc_deleteMessage;"; };
    MFD_BTN(MFD_24,QUOTE(New message)) buttonUp="createDialog 'hct_h60_jvmf_writeDialog';"; };
    MFD_BTN(MFD_23,QUOTE(Prev MSG)) buttonUp="[hct_vehicle,'cycle', -1] call hct_h60_jvmf_fnc_mfdInteraction;"; };
    MFD_BTN(MFD_22,QUOTE(Next MSG)) buttonUp="[hct_vehicle,'cycle', 1] call hct_h60_jvmf_fnc_mfdInteraction;"; };
    MFD_BTN(MFD_21,QUOTE(Sel Waypt)) buttonUp="[hct_vehicle,'waypt'] call hct_h60_jvmf_fnc_mfdInteraction;"; };
    MFD_BTN(MFD_3,QUOTE(ACK)) buttonUp="[hct_vehicle, 'ACK'] call hct_h60_jvmf_fnc_reply"; };
    MFD_BTN(MFD_4,QUOTE(WILCO)) buttonUp="[hct_vehicle, 'WILCO'] call hct_h60_jvmf_fnc_reply"; };
    MFD_BTN(MFD_5,QUOTE(HAVECO)) buttonUp="[hct_vehicle, 'HAVECO'] call hct_h60_jvmf_fnc_reply"; };
    MFD_BTN(MFD_6,QUOTE(CANTCO)) buttonUp="[hct_vehicle, 'CANTCO'] call hct_h60_jvmf_fnc_reply"; };
    MFD_BTN(MFD_15,QUOTE(IVHMS)) buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_IVHMS, true)] call hct_h60_mfd_fnc_switchPage); };
};

class flir {
    condition= MAINPAGE(MFD_PAGE_INDEX,MFD_PAGE_FLIR);
    class stowed {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,FLIR_MODE_STOWED);
        MFD_BTN(MFD_1,QUOTE(DEPLOY FLIR))
            buttonUp= QUOTE([ARR_3((_this select 0), 'UNSTOW', MFD_PAGE_INDEX)] call hct_h60_flir_fnc_interaction);
        };
    };
    class home {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,MFD_PAGE_FLIR);
        MFD_BTN(MFD_1,QUOTE(WPN MENU))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, FLIR_MODE_ATTACK, true)] call hct_h60_mfd_fnc_switchPage);
        };
        MFD_BTN(MFD_6,QUOTE(LSR MENU))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, FLIR_MODE_LASER, true)] call hct_h60_mfd_fnc_switchPage);
        };
        MFD_BTN(MFD_11,QUOTE(Slew To Waypoint)) buttonUp="[hct_vehicle,'WAYPT_SLEW'] call hct_h60_flir_fnc_interaction"; };
        MFD_BTN(MFD_12,QUOTE(Create Waypoint)) buttonUp="[hct_vehicle,'WAYPT_CREATE'] call hct_h60_flir_fnc_interaction"; };
    };
    class attack {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,FLIR_MODE_ATTACK);
        MFD_BTN(MFD_1,QUOTE(DECLUTTER))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_FLIR, true)] call hct_h60_mfd_fnc_switchPage);
        };
        MFD_BTN(MFD_6,QUOTE(LSR MENU))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, FLIR_MODE_LASER, true)] call hct_h60_mfd_fnc_switchPage);
        };
        MFD_BTN(MFD_7,QUOTE(Primary Channel)) buttonUp="[hct_vehicle,'PRI_CHAN'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_8,QUOTE(Alternative Channel)) buttonUp="[hct_vehicle,'ALT_CHAN'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_9,QUOTE(Launch Trajectory)) buttonUp="[hct_vehicle,'HF_TRAJ'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_12,QUOTE(Weapon Control))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, FLIR_MODE_WPN_ASSIGN, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };
    class weapon_assign {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,FLIR_MODE_WPN_ASSIGN);
        MFD_BTN(MFD_12,QUOTE(Weapon Control))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, FLIR_MODE_ATTACK, true)] call hct_h60_mfd_fnc_switchPage);
        };
        MFD_BTN(MFD_7,QUOTE(Pilot)) buttonUp="[hct_vehicle,'RIB','PILOT'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_8,QUOTE(Copilot)) buttonUp="[hct_vehicle,'RIB','COPILOT'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_9,QUOTE(Pilot)) buttonUp="[hct_vehicle,'ROB','PILOT'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_10,QUOTE(Copilot)) buttonUp="[hct_vehicle,'ROB','COPILOT'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_11,QUOTE(MASTER_ARM)) buttonUp= "call hct_h60_weapons_fnc_keyMasterArm;"; };

        MFD_BTN(MFD_24,QUOTE(Pilot)) buttonUp="[hct_vehicle,'LIB','PILOT'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_23,QUOTE(Copilot)) buttonUp="[hct_vehicle,'LIB','COPILOT'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_22,QUOTE(Pilot)) buttonUp="[hct_vehicle,'LOB','PILOT'] call hct_h60_weapons_fnc_interaction"; };
        MFD_BTN(MFD_21,QUOTE(Copilot)) buttonUp="[hct_vehicle,'LOB','COPILOT'] call hct_h60_weapons_fnc_interaction"; };
    };
    class laser {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,FLIR_MODE_LASER);
        MFD_BTN(MFD_1,QUOTE(WPN MENU))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, FLIR_MODE_ATTACK, true)] call hct_h60_mfd_fnc_switchPage);
        };
        MFD_BTN(MFD_6,QUOTE(DECLUTTER))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_FLIR, true)] call hct_h60_mfd_fnc_switchPage);
        };
        MFD_BTN(MFD_7,QUOTE(Laser Spot Tracker Channel)) buttonUp="[hct_vehicle,'LST_CHAN'] call hct_h60_flir_fnc_interaction"; };
        MFD_BTN(MFD_8,QUOTE(Laser Spot Tracker Mode)) buttonUp="[hct_vehicle,'LST_MODE'] call hct_h60_flir_fnc_interaction"; };
        MFD_BTN(MFD_24,QUOTE(Laser Designator Channel)) buttonUp="[hct_vehicle,'LRFD_CHAN'] call hct_h60_flir_fnc_interaction"; };
    };

    // MFD_BTN(MFD_20,QUOTE(MSL)) buttonUp="[hct_vehicle,'SEL_MSL'] call hct_h60_weapons_fnc_interaction"; };
    // MFD_BTN(MFD_23,QUOTE(RKT)) buttonUp="[hct_vehicle,'SEL_RKT'] call hct_h60_weapons_fnc_interaction"; };
    // MFD_BTN(MFD_24,QUOTE(GUN)) buttonUp="[hct_vehicle,'SEL_GUN'] call hct_h60_weapons_fnc_interaction"; };
};

class nd {
    condition = MAINPAGE(MFD_PAGE_INDEX,MFD_PAGE_ND);
    class SUBPAGE_ALL {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,ND_MODE_ALL);
        MFD_BTN(MFD_2,QUOTE(Declutter))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, ND_MODE_NAV, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };
    class SUBPAGE_NAV {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,ND_MODE_NAV);
        MFD_BTN(MFD_2,QUOTE(Declutter))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, ND_MODE_CMWS, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };
    class SUBPAGE_CMWS {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,ND_MODE_CMWS);
        MFD_BTN(MFD_2,QUOTE(Declutter))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, ND_MODE_HOVER, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };
    class SUBPAGE_HOVER {
        condition = USERVAL_EQ(MFD_PAGE_INDEX,ND_MODE_HOVER);
        MFD_BTN(MFD_2,QUOTE(Declutter))
            buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, ND_MODE_ALL, true)] call hct_h60_mfd_fnc_switchPage);
        };
    };

    class RegularRightPanel {
        condition= USERVAL_EQ(USERMFDV_CAS,0);
        MFD_BTN(MFD_9,QUOTE(Next Waypoint)) buttonUp="[hct_vehicle,""cycle"", 1] call hct_h60_fms_fnc_interaction_waypoint;"; };
        MFD_BTN(MFD_10,QUOTE(Previous Waypoint)) buttonUp="[hct_vehicle,""cycle"", -1] call hct_h60_fms_fnc_interaction_waypoint;"; };
    };
    class CASOverlayOpen {
        condition= USERVAL_GT(USERMFDV_CAS,0); // HELP TODO
        MFD_BTN(MFD_9,QUOTE(Hide CAS Display)) buttonUp="[hct_vehicle,'false', true] call hct_h60_cas_fnc_updateOverlayList;"; };
    };
    MFD_BTN(MFD_15,QUOTE(IVHMS)) buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_IVHMS, true)] call hct_h60_mfd_fnc_switchPage); };
};

class ccfs_menu {
    condition= USERVAL_EQ(MFD_PAGE_INDEX,MFD_PAGE_CCFS_MENU);
    MFD_BTN(MFD_20,QUOTE(Join game))
        buttonUp= QUOTE([ARR_3((_this select 0), 1, MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_ccfs_interaction_ccfs);
    };
    MFD_BTN(MFD_21,QUOTE(Next room))
        buttonUp= QUOTE([ARR_3((_this select 0), 2, MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_ccfs_interaction_ccfs);
    };
    MFD_BTN(MFD_22,QUOTE(Prev room))
        buttonUp= QUOTE([ARR_3((_this select 0), 3, MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_ccfs_interaction_ccfs);
    };
    MFD_BTN(MFD_23,QUOTE(Host game))
        buttonUp= QUOTE([ARR_3((_this select 0), 4, MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_ccfs_interaction_ccfs);
    };
    MFD_BTN(MFD_15,QUOTE(IVHMS))
        buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_IVHMS, true)] call hct_h60_mfd_fnc_switchPage);
    };
};

class ccfs_game {
    condition= USERVAL_EQ(MFD_PAGE_INDEX,MFD_PAGE_CCFS);
    MFD_BTN(MFD_1,QUOTE(Exit))
        buttonUp= QUOTE([ARR_3((_this select 0), 5, MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_ccfs_interaction_ccfs);
    };
    MFD_BTN(MFD_6,QUOTE(Pause/Play))
        buttonUp= QUOTE([ARR_3((_this select 0), 6, MFD_PAGE_INDEX)] call hct_h60_mfd_fnc_ccfs_interaction_ccfs);
    };
    MFD_BTN(MFD_15,QUOTE(IVHMS))
        buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_IVHMS, true)] call hct_h60_mfd_fnc_switchPage);
    };
};

class ivhms {
    condition= USERVAL_EQ(MFD_PAGE_INDEX,MFD_PAGE_IVHMS);
    MFD_BTN(MFD_4,QUOTE(Exit))
        buttonUp= QUOTE([ARR_4((_this select 0), MFD_PAGE_INDEX, MFD_PAGE_IVHMS_NUMS, true)] call hct_h60_mfd_fnc_switchPage);
    };
};
