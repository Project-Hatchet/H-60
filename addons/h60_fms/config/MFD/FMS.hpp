borderLeft=0;
borderRight=0;
borderTop=0;
borderBottom=0;
color[]=common_green;
enableParallax=0;
font="EtelkaMonospacePro";
class material {
	ambient[] = {1, 1, 1, 1};
	diffuse[] = {0.5, 0.5, 0.5, 1};
	emissive[] = {100, 100, 100, 1};
};
class Bones {

}; // Bones
class Draw {
	#include "fms\header_draw.hpp"
	class menu {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_MENU);
		#include "fms\menu_draw.hpp"
	}; // menu
	class checklists {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_LISTS_MENU);
		#include "fms\checklists_draw.hpp"
	}; // checklists
	class checklists_start_1 {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_LISTS_STARTUP_1);
		#include "fms\checklists_start_1_draw.hpp"
	}; // checklists_startup_1
	class checklists_start_2 {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_LISTS_STARTUP_2);
		#include "fms\checklists_start_2_draw.hpp"
	}; // checklists_startup_2
	class checklists_STOP_1 {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_LISTS_SHUTDOWN_1);
		#include "fms\checklists_stop_1_draw.hpp"
	}; // checklists_startup_1
	class checklists_STOP_2 {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_LISTS_SHUTDOWN_2);
		#include "fms\checklists_stop_2_draw.hpp"
	}; // checklists_startup_2
	class nav_menu {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_NAV_MENU);
		#include "fms\nav_menu_draw.hpp"
	}; // checklists_startup_2
	class nav_waypoint {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_NAV_WAYPOINT);
		#include "fms\nav_waypoint_draw.hpp"
	}; // nav_waypoint
	class nav_import {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_NAV_IMPORT);
		#include "fms\nav_import_draw.hpp"
	}; // nav_import
	class performance {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_PERFORMANCE);
		#include "fms\performance_draw.hpp"
	}; // checklists_startup_2
	class wpn {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_WPN);
		#include "fms\wpn_draw.hpp"
	}; // wpn
	#include "fms\wpn_store_draw.hpp"
	class nav_locations_list {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_LIST);
		#include "fms\nav_locations_list.hpp"
	}; // nav_locations_list
	class nav_locations_sel {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_NAV_LOCATIONS_SEL);
		#include "fms\nav_locations_sel.hpp"
	}; // nav_locations_sel
	class MSN {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_MSN);
		#include "fms\mission_draw.hpp"
	}; // MSN
	class CMWS {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_CMWS);
		#include "fms\cmws_draw.hpp"
	}; // CMWS
	class FLIR {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_FLIR);
		#include "fms\flir_draw.hpp"
	}; // FLIR
	class EOS_SCAN {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_EOS_SCAN);
		#include "fms\scan_draw.hpp"
	}; // EOS_SCAN
	class EOS_LASER {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_EOS_LASER);
		#include "fms\laser_draw.hpp"
	}; // EOS_LASER
	class EOS_CODES {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_EOS_CODES);
		#include "fms\codes_draw.hpp"
	}; // EOS_CODES
	class EOS_POINT {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_EOS_POINT);
		#include "fms\point_draw.hpp"
	}; // EOS_POINT
	class HUD {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_HUD);
		#include "fms\hud_draw.hpp"
	}; // nav_wpn
	class PERFORMANCE_PLANNING {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_PERFPLAN);
		#include "fms\performance_planning_draw.hpp"
	}; // nav_wpn
	class COMM_ACRE {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_COMM_ACRE);
		#include "fms\comm_acre_draw.hpp"
	}; // COMM
	class COMM_INFO_ACRE {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_COMM_INFO_ACRE);
		#include "fms\comm_info_acre_draw.hpp"
	}; //COMM_INFO_ACRE
	class COMM_PRESETS_ACRE {
		condition = COND_ISNUMBER(FMS_PAGE_INDEX,FMS_PAGE_COMM_PRESETS_ACRE);
		#include "fms\comm_presets_acre.hpp"
	}; //COMM_PRESETS_ACRE
}; // Draw
