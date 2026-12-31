#include "\z\ace\addons\main\script_macros.hpp"

// Identifiers use PREFIX hct (hct_h60_<component>_...), but the files still ship
// under the frozen $PBOPREFIX$ z\vtx\addons\<COMPONENT_PATH> (models bake those
// paths in). CBA builds every PREP / COMPILE_FILE / QPATHTOF path from PREFIX and
// COMPONENT, so the two path primitives are pointed at the real location; each
// addon's script_component.hpp defines COMPONENT_PATH (its $PBOPREFIX$ leaf).
// Only own-component paths are supported: PATHTOEF is removed so a use fails loudly.
#undef PATHTO_SYS
#define PATHTO_SYS(var1,var2,var3) \MAINPREFIX\vtx\SUBPREFIX\COMPONENT_PATH\var3.sqf
#undef PATHTOF_SYS
#define PATHTOF_SYS(var1,var2,var3) \MAINPREFIX\vtx\SUBPREFIX\COMPONENT_PATH\var3
#undef PATHTOEF
#undef QPATHTOEF

#define ANIMSRC(name,src,per,init) \
class name { \
  source=QUOTE(src); \
  animPeriod=per; \
  initPhase=init; \
}

#define ANIM_INIT(name,init) class name : name {initPhase = init;}

// The common base every H-60 variant derives from (owned by uh60_config).
// Use these instead of the literal so the base name lives in one place.
#define BASE_CLASS hct_H60_base
#define QBASE_CLASS "hct_H60_base"
// Variant trait lookup: config hct_trait_<name> on the vehicle class, cached.
#define GET_TRAIT(veh,name) ([veh, name] call hct_h60_main_fnc_getTrait)
#define HAS_TRAIT(veh,name) (GET_TRAIT(veh,name) isEqualTo 1)
#define LACKS_TRAIT(veh,name) (GET_TRAIT(veh,name) isNotEqualTo 1)

#define POS_MOVE_CABIN_COCKPIT {0.023875,4.2461,-0.577079}
#define IS_NOT_ZEUS if !(isNull curatorCamera) exitWith {false}
#define IS_IN_H60 IS_NOT_ZEUS; \
  private _unit = call CBA_fnc_currentUnit; \
  private _vehicle = vehicle _unit; \
  if !(_vehicle isKindOf QBASE_CLASS) exitWith {false}

#define IS_EITHER_PILOT IS_IN_H60; \
if (_unit isNotEqualTo (driver _vehicle) && {(_vehicle unitTurret _unit) isNotEqualTo [0]}) exitWith {false}

// User MFD Values: the one list of number boxes (setUserMFDValue / userN in MFD config).
// Every index is claimed here and nowhere else; scripts and config use these names, never
// the bare number. mfdMaxUserValues (h60_anvishud) is the size of the row.
// A name that other macros alias (the page indexes) keeps its comment on the line above:
// a trailing comment leaves a space in the value, and that space ends up in MFD conditions.
#define USERMFDV_WAYPOINTDIRECTION 0 // Waypoint Direction DTK
#define USERMFDV_WAYPOINTDISTANCE 1 // Waypoint Distance 2D
#define USERMFDV_WAYPOINT1X 2 // Waypoint 1 X
#define USERMFDV_WAYPOINT1Y 3 // Waypoint 1 Y
#define USERMFDV_WAYPOINT2X 4 // Waypoint 2 X
#define USERMFDV_WAYPOINT2Y 5 // Waypoint 2 Y
// Shared: the CCFS game draws with the first two waypoint pairs while its page is up
#define USERMFDV_CCFS_PADDLE0 USERMFDV_WAYPOINT1X
#define USERMFDV_CCFS_PADDLE1 USERMFDV_WAYPOINT1Y
#define USERMFDV_CCFS_BALLX USERMFDV_WAYPOINT2X
#define USERMFDV_CCFS_BALLY USERMFDV_WAYPOINT2Y
#define USERMFDV_WAYPOINT3X 6 // Waypoint 3 X
#define USERMFDV_WAYPOINT3Y 7 // Waypoint 3 Y
#define USERMFDV_WAYPOINT4X 8 // Waypoint 4 X
#define USERMFDV_WAYPOINT4Y 9 // Waypoint 4 Y
#define USERMFDV_TACFLIRX 10 // TAC FLIR x UNUSED
#define USERMFDV_TACFLIRY 11 // TAC FLIR Y UNUSED
#define USERMFDV_FDRALT 12 // Flight Director Radar Altitude
#define USERMFDV_FDALTP 13 // Flight Director Altitude Pressure
#define USERMFDV_FDALT 14 // Flight Director Altitude
#define USERMFDV_ANVISHUDMODE 15 // ANVIS HUD Mode
// JVMF Type
#define USERMFDV_JVMFTYPE 16
#define USERMFDV_ROTORRPM 17 // Rotor RPM UNUSED
#define USERMFDV_TACCENTERMODE 18 // TAC Center Mode
#define USERMFDV_ENG1NG 19 // Engine 1 NG
#define USERMFDV_ENG1NP 20 // Engine 1 NP
#define USERMFDV_ENG1TGT 21 // Engine 1 TGT
#define USERMFDV_ENG1TQ 22 // Engine 1 TQ
// MFD 1 Page Index
#define USERMFDV_MFD1PAGE 23
// MFD 2 Page Index
#define USERMFDV_MFD2PAGE 24
// MFD 3 Page Index
#define USERMFDV_MFD3PAGE 25
// MFD 4 Page Index
#define USERMFDV_MFD4PAGE 26
#define USERMFDV_TACSHIPX 27 // TAC Ship X
#define USERMFDV_TACSHIPY 28 // TAC Ship Y
#define USERMFDV_TACCURSORX 29 // TAC Cursor X
#define USERMFDV_TACCURSORY 30 // TAC Cursor Y
// FMS 1 Page Index
#define USERMFDV_FMS1PAGE 31
// FMS 2 Page Index
#define USERMFDV_FMS2PAGE 32
#define USERMFDV_WAYPOINT5X 33 // Waypoint 5 X
#define USERMFDV_WAYPOINT5Y 34 // Waypoint 5 Y
#define USERMFDV_WAYPOINT6X 35 // Waypoint 6 X
#define USERMFDV_WAYPOINT6Y 36 // Waypoint 6 Y
#define USERMFDV_VELOCITYX 37 // Velocity X
#define USERMFDV_VELOCITYY 38 // Velocity Y
#define USERMFDV_MFDSOI 39 // MFD SOI State
#define USERMFDV_MFDTACZOOM 40 // MFD TAC Zoom
#define USERMFDV_FDIAS 41 // Flight Director Indicated Airspeed
#define USERMFDV_FDHDG 42 // Flight Director Heading
#define USERMFDV_JVMF1 43 // JVMF 1 UNUSED
#define USERMFDV_JVMF2 44 // JVMF 2 UNUSED
#define USERMFDV_ENG2NG 45 // Engine 2 NG
#define USERMFDV_ENG2NP 46 // Engine 2 NP
#define USERMFDV_ENG2TGT 47 // Engine 2 TGT
#define USERMFDV_ENG2TQ 48 // Engine 2 TQ
#define USERMFDV_ESIS 49  // ESIS countdown
#define USERMFDV_FUELTANK 50  // FUEL TANK STATUS - 1 with the ERFS installed
#define USERMFDV_FUEL1 51  // No.1 tank, lb
#define USERMFDV_FUEL2 52  // No.2 tank, lb
#define USERMFDV_CAS 53 // CAS OVERLAY Caution and Advisory System
#define USERMFDV_TAC_CENTER 54
#define USERMFDV_TAC_ALIGN 55
#define USERMFDV_TAC_ZOOM 56
#define USERMFDV_TAC_MOVE 57
// FLIR deployed, 1 / 0 - draws the FLIR line of sight on the HMD
#define USERMFDV_HMD_FLIRCUE 62
// What points the EOS, 0 none (stowed) / 1 MAN / 2 FPLN / 3 ACTIVE TGT - FMS EOS POINT CONTROL page
#define USERMFDV_EOSPOINT 63
// 8)   //HMD Color R
#define USERMFDV_HMD_R 58
// 9)   //HMD Color G
#define USERMFDV_HMD_G 59
// 10)  //HMD Color B
#define USERMFDV_HMD_B 60
// 11)  //HMD Brighhtness
#define USERMFDV_HMD_A 61
// Free: 65, 84, 85, 88, 89 (the fixed caution lines the boxes replaced)
#define USERMFDV_STNHANGL 64 // Left station hang, 1 / 0 - the red cross on the FLIR weapons page
// The EICAS caution / advisory boxes (h60_mfd pages\cautions\boxes_*.hpp, written by
// h60_cas fnc_drawBoxes). One value for each caution box: how many of its lines, from the
// top, are unacknowledged
#define USERMFDV_BOXUL 66 // upper left
#define USERMFDV_BOXUR 67 // upper right
#define USERMFDV_BOXML 68 // middle left
#define USERMFDV_BOXMR 69 // middle right
#define USERMFDV_BOXLC 70 // lower centre
#define USERMFDV_BOXLR 71 // lower right, the overflow box
#define USERMFDV_BOXLLPAGING 72 // lower left (advisories) has more than one page: paging arrows, 1 / 0
#define USERMFDV_BOXLRPAGING 73 // lower right: the same
// Weapon status, 0 NOT INST / 1 SAFE / 2 ARM - FMS weapons pages, MFD weapon control page
// (written by h60_weapons fnc_updateArmStatus)
#define USERMFDV_WPN_ROCKETS 74
#define USERMFDV_WPN_GUN 75
#define USERMFDV_WPN_HELLFIRE 76
#define USERMFDV_WPN_MINIL 77
#define USERMFDV_WPN_MINIR 78
#define USERMFDV_WPN_MASTER 79
// The pilot's selected weapon: 0 none of these, 1 rockets, 2 gun, 3 Hellfire, 4 miniguns
#define USERMFDV_WPN_SELECTED 80
#define USERMFDV_WPN_WOWOVRD 81 // Weapons' weight on wheels override, 1 ON / 0 OFF - FMS weapons page
#define USERMFDV_WPN_RKTMODE 83 // Rocket fire mode, 0 Single / 1 Ripple - FMS ROCKETS page
#define USERMFDV_STNHANGR 82 // Right station hang, 1 / 0 - the red cross on the FLIR weapons page
#define USERMFDV_CMWSFAIL 86 // CMWS failed, 1 / 0 - the ASE symbols on the TAC and FLIR pages
#define USERMFDV_FLIRFAIL 87 // FLIR failed, 1 / 0 - read by the FLIR pages
#define USERMFDV_IVHMSMODIFIED 88 // H-60 CONFIG on the IVHMS page is not STANDARD, 1 / 0 - fnc_ivhmsConfig
#define USERMFDV_HELLFIRE_BOX 90 // HF engagement box
#define USERMFDV_HELLFIRE_TRA 91 // HF Trajectory
#define USERMFDV_PRI_CH 92 // PRI CHAN
#define USERMFDV_ALT_CH 93 // ALT CHAN
#define USERMFDV_LST 94 // LST
#define USERMFDV_LRFD 95 // LRFD
#define USERMFDV_ADVISORIES 96 // ADVISORIES
#define USERMFDV_LST_MODE 97 // LST MODE
#define USERMFDV_FUELERFS 98 // ERFS tank, lb
#define USERMFDV_FUELTOTAL 99 // Total fuel, lb
// HeliSim state, from Core - written by uh60_helisim fn_updateCockpit on the aircraft's owner
#define USERMFDV_BARALT 100 // Barometric altitude, m
#define USERMFDV_RADALT 101 // Radar altitude, m
#define USERMFDV_IAS 102 // Airspeed, m/s
#define USERMFDV_GS 103 // Ground speed, m/s
#define USERMFDV_WINDDIR 104 // Wind, direction it blows toward, deg
#define USERMFDV_ONGROUND 105 // On the ground, 1 / 0
#define USERMFDV_BALL 106 // Trim ball, g - positive is ball left
#define USERMFDV_TQLIMIT 107 // Continuous torque limit now in force, % - fn_updateLimits
#define USERMFDV_POWERON 108 // Nr limits, power on 1 / power off 0 - fn_updateLimits

// User MFD Texts: the one list of text boxes (setUserMFDText / source = "userText" in MFD
// config). Same rule as the values above. The row is the same size as the value row.
// Several boxes are used by more than one page. That is safe only because those pages are
// never drawn at the same time on one screen, and fnc_switchPage blanks boxes 1-19 and 31-40 when the
// IVHMS page is left. A share is written as a second name that points at the first.
// Free: 0, 12, 26-29, 43, 44, and everything from 101 up.
#define USERMFDT_WPNAME 7 // Selected waypoint name - FMS, ND, PFD, HMD
#define USERMFDT_WPTOF 8 // Selected waypoint time of flight - FMS, ND, PFD, HMD
#define USERMFDT_WIND 9 // Wind speed, kt - ND, PFD (written by h60_helisim fn_updateCockpit)
#define USERMFDT_FLIRTAPE 10 // FLIR page text tape: payload status (h60_flir), laser / weapon status (h60_weapons)
#define USERMFDT_STABANGLE 11 // Stabilator angle - PFD
#define USERMFDT_OVERLAY1 14 // Caution overlay on the ND and TAC pages, lines 1-6
#define USERMFDT_OVERLAY2 15
#define USERMFDT_OVERLAY3 16
#define USERMFDT_OVERLAY4 17
#define USERMFDT_OVERLAY5 18
#define USERMFDT_OVERLAY6 19
#define USERMFDT_FMS1 20 // FMS page lines 1-5: every FMS page with dynamic text, both FMS screens
#define USERMFDT_FMS2 21
#define USERMFDT_FMS3 22
#define USERMFDT_FMS4 23
#define USERMFDT_FMS5 24
#define USERMFDT_FMS6 25 // FMS weapon pages, sixth line
#define USERMFDT_JVMFHEAD 30 // JVMF sender / recipient, or title
#define USERMFDT_JVMF1 31 // JVMF message lines 1-10
#define USERMFDT_JVMF2 32
#define USERMFDT_JVMF3 33
#define USERMFDT_JVMF4 34
#define USERMFDT_JVMF5 35
#define USERMFDT_JVMF6 36
#define USERMFDT_JVMF7 37
#define USERMFDT_JVMF8 38
#define USERMFDT_JVMF9 39 // also the JVMF position label on the ND
#define USERMFDT_JVMF10 40
#define USERMFDT_JVMFREPLY 41 // JVMF last reply
#define USERMFDT_JVMFCOUNT 42 // JVMF "message n/N" - written by fnc_drawJVMF, no page draws it
#define USERMFDT_HOOK1 45 // TAC map hook info, lines 1-4
#define USERMFDT_HOOK2 46
#define USERMFDT_HOOK3 47
#define USERMFDT_HOOK4 48
#define USERMFDT_CCFS 49 // CCFS game announcement / room number
// The EICAS caution / advisory boxes, one text for each line, top line first
#define USERMFDT_BOXUL1 50 // upper left
#define USERMFDT_BOXUL2 51
#define USERMFDT_BOXUL3 52
#define USERMFDT_BOXUR1 53 // upper right
#define USERMFDT_BOXUR2 54
#define USERMFDT_BOXUR3 55
#define USERMFDT_BOXML1 56 // middle left
#define USERMFDT_BOXML2 57
#define USERMFDT_BOXML3 58
#define USERMFDT_BOXML4 59
#define USERMFDT_BOXML5 60
#define USERMFDT_BOXML6 61
#define USERMFDT_BOXMR1 62 // middle right
#define USERMFDT_BOXMR2 63
#define USERMFDT_BOXMR3 64
#define USERMFDT_BOXMR4 65
#define USERMFDT_BOXMR5 66
#define USERMFDT_BOXMR6 67
#define USERMFDT_BOXLC1 68 // lower centre
#define USERMFDT_BOXLC2 69
#define USERMFDT_BOXLL1 70 // lower left, the advisories
#define USERMFDT_BOXLL2 71
#define USERMFDT_BOXLL3 72
#define USERMFDT_BOXLL4 73
#define USERMFDT_BOXLL5 74
#define USERMFDT_BOXLL6 75
#define USERMFDT_BOXLR1 76 // lower right, the overflow box
#define USERMFDT_BOXLR2 77
#define USERMFDT_BOXLR3 78
#define USERMFDT_BOXLR4 79
#define USERMFDT_BOXLR5 80
#define USERMFDT_BOXLR6 81
#define USERMFDT_BOXLLPAGE 82 // "PAGE n OF N" under the lower left box
#define USERMFDT_BOXLRPAGE 83 // "PAGE n OF N" under the lower right box
// The FMS's EOS CONTROL and SCAN CONTROL pages (written by h60_flir fnc_updateEosText)
#define USERMFDT_EOSMENU 84 // the Mission Systems menu's EOS line, with an arrow when one is fitted
#define USERMFDT_EOSSTATE 85 // ON / WARMUP / STANDBY
#define USERMFDT_EOSRATE 86 // scan rate, LOW / HIGH
#define USERMFDT_EOSWIDTH 87 // scan width, degrees to each side
#define USERMFDT_EOSSCAN 88 // scan mode, ON / OFF
// and its LASER CONTROL page. SAFE and ARM have a text each because their colours differ
#define USERMFDT_LSRSAFE 89 // the laser's own master arm: SAFE, or empty
#define USERMFDT_LSRARM 90 // ARM, or empty
#define USERMFDT_LSRON 91 // LRF/D: ON while the laser is firing, else OFF
#define USERMFDT_LSRRANGE 92 // last range lased, km
// and the LASER CODES page: each designator's line, in use (green) or not (white), else empty
#define USERMFDT_DSG1ON 93
#define USERMFDT_DSG1OFF 94
#define USERMFDT_DSG2ON 95
#define USERMFDT_DSG2OFF 96
#define USERMFDT_LSTCODE 97 // the spot tracker's code
#define USERMFDT_PTFPLN 98 // EOS POINT CONTROL page: the FPLN, MAN and ACTIVE TGT lines
#define USERMFDT_PTMAN 99
#define USERMFDT_PTTGT 100
// The IVHMS page (fnc_ivhms): 1-6 are its own, the rest it borrows while it is up
#define USERMFDT_IVHMS_FRAMEWORK 1
#define USERMFDT_IVHMS_AIRCRAFT 2
#define USERMFDT_IVHMS_VEHICLE 3
#define USERMFDT_IVHMS_DATE 4
#define USERMFDT_IVHMS_MODULES1 5
#define USERMFDT_IVHMS_MODULES2 6
#define USERMFDT_IVHMS_MODULES3 USERMFDT_WPNAME
#define USERMFDT_IVHMS_CONFIG USERMFDT_WIND
#define USERMFDT_IVHMS_ACELABEL 13 // written by fnc_ivhms, no page draws it
#define USERMFDT_IVHMS_CBALABEL USERMFDT_OVERLAY2 // written by fnc_ivhms; the IVHMS page does not draw it
#define USERMFDT_IVHMS_INTEGRITY1 USERMFDT_JVMF1
#define USERMFDT_IVHMS_INTEGRITY2 USERMFDT_JVMF2
#define USERMFDT_IVHMS_MODS1 USERMFDT_JVMF8
#define USERMFDT_IVHMS_MODS2 USERMFDT_JVMF9
#define USERMFDT_IVHMS_MODS3 USERMFDT_JVMF10
#define USERMFDT_IVHMS_GAME USERMFDT_HOOK1
#define USERMFDT_IVHMS_BUILD USERMFDT_HOOK2
#define USERMFDT_IVHMS_OS USERMFDT_HOOK3
#define USERMFDT_IVHMS_ACEVER USERMFDT_HOOK4
#define USERMFDT_IVHMS_CBAVER USERMFDT_CCFS

#define USERNNN(index) user##index
#define USER_EQ(index,val) QUOTE(USERNNN(index) == val)
#define USER_LT(index,val) QUOTE(USERNNN(index) < val)
#define USER_GT(index,val) QUOTE(USERNNN(index) > val)
#define USER_BT(index,val1,val2) QUOTE((USERNNN(index) > val1) * (USERNNN(index) < val2))
#define USERVAL_EQ(index,val) QUOTE(((getUserMFDValue _this) select index) == val)
#define USERVAL_GT(index,val) QUOTE(((getUserMFDValue _this) select index) > val)
#define USERVAL_LT(index,val) QUOTE(((getUserMFDValue _this) select index) < val)
#define USERVAL_BT(index,val1,val2) QUOTE((((getUserMFDValue _this) select index) > val1) * (((getUserMFDValue _this) select INDEX) < val2))

// hiddenSelections[] = {
#define HIDDENSELECTION_EM_OVERHEAD 0 // emmisive_overhead,
#define HIDDENSELECTION_EM_DASH 1 // emmisive_frontDash,
#define HIDDENSELECTION_EM_PEDESTAL 2 // emmisive_pedestal,
#define HIDDENSELECTION_EM_RALT 3 // emmisive_ralt,
#define HIDDENSELECTION_EM_ALTP 4 // emmisive_altp,
#define HIDDENSELECTION_EM_ALT 5 // emmisive_alt,
#define HIDDENSELECTION_EM_IAS 6 // emmisive_ias,
#define HIDDENSELECTION_EM_HDG 7 // emmisive_hdg,
#define HIDDENSELECTION_MAP_MFD1 8 // MAP_MFD1,
#define HIDDENSELECTION_MAP_MFD2 9 // MAP_MFD2,
#define HIDDENSELECTION_MAP_MFD3 10 // MAP_MFD3,
#define HIDDENSELECTION_MAP_MFD4 11 // MAP_MFD4,
#define HIDDENSELECTION_MAP_OVERLAY1 12 // MAP_OVERLAY1,
#define HIDDENSELECTION_MAP_OVERLAY2 13 // MAP_OVERLAY2,
#define HIDDENSELECTION_MAP_OVERLAY3 14 // MAP_OVERLAY3,
#define HIDDENSELECTION_MAP_OVERLAY4 15 // MAP_OVERLAY4,
#define HIDDENSELECTION_HULL 16 // Exterrior_Hull,
#define HIDDENSELECTION_MISC 17 // Exterrior_Misc,
#define HIDDENSELECTION_TAIL 18 // Exterrior_Tail,
#define HIDDENSELECTION_MARKINGS 19 // markings,
#define HIDDENSELECTION_NUMBER_L1 20 // left_num_1,
#define HIDDENSELECTION_NUMBER_L2 21 // left_num_2,
#define HIDDENSELECTION_NUMBER_R1 22 // right_num_1,
#define HIDDENSELECTION_NUMBER_R2 23 // right_num_2,
#define HIDDENSELECTION_FUELPROBE 24 // Fuel_Probe,
#define HIDDENSELECTION_MLASS 25 // hs_mlass_co,
#define HIDDENSELECTION_LASS 26 // hs_lass_co,
#define HIDDENSELECTION_FULL60M 27 // hs_full60m_co,
#define HIDDENSELECTION_ESSS 28 // hs_esss,
#define HIDDENSELECTION_EM_GOARND 29 // emmisive_goarnd,
#define HIDDENSELECTION_EM_HOVER 30 // emmisive_hvr,
#define HIDDENSELECTION_EM_FMS 31 // emmisive_fms,
#define HIDDENSELECTION_EM_CPLD 32 // emmisive_cpld,
#define HIDDENSELECTION_EM_VS 33 // emmisive_vs

#define HIDDENSELECTIONS "emmisive_overhead", \
          "emmisive_frontDash", \
          "emmisive_pedestal", \
          "emmisive_ralt", \
          "emmisive_altp", \
          "emmisive_alt", \
          "emmisive_ias", \
          "emmisive_hdg", \
          "MAP_MFD1", \
          "MAP_MFD2", \
          "MAP_MFD3", \
          "MAP_MFD4", \
          "MAP_OVERLAY1", \
          "MAP_OVERLAY2", \
          "MAP_OVERLAY3", \
          "MAP_OVERLAY4", \
          "Exterrior_Hull", \
          "Exterrior_Misc", \
          "Exterrior_Tail", \
          "markings", \
          "left_num_1", \
          "left_num_2", \
          "right_num_1", \
          "right_num_2", \
          "Fuel_Probe", \
          "hs_mlass_co", \
          "hs_lass_co", \
          "hs_full60m_co", \
          "hs_esss", \
          "emmisive_goarnd", \
          "emmisive_hvr", \
          "emmisive_fms", \
          "emmisive_cpld", \
          "emmisive_vs"

// #ifdef PREP
//     #undef PREP
//     #define PREP(fncName) DFUNC(fncName) = compile preprocessFileLineNumbers QPATHTOF(functions\DOUBLES(fnc,fncName).sqf)
// #else
//     #define PREP(fncName) DFUNC(fncName) = compile preprocessFileLineNumbers QPATHTOF(functions\DOUBLES(fnc,fncName).sqf)
// #endif
