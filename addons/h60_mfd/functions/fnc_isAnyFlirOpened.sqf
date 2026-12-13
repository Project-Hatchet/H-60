#include "\z\vtx\addons\uh60_mfd\script_component.hpp"
/*
 * Author: Ampersand
 * Checks if any MFD is on the FLIR page
 *
 * Arguments:
 * NONE
 *
 * Return Value:
 * 0: FLIR on any MFD <BOOLEAN>
 *
 * Example:
 * [] call hct_h60_mfd_fnc_isAnyFlirOpened
 */

#include "..\config\mfdDefines.hpp"

if (isNil "hct_vehicle" || {isNull hct_vehicle}) exitWith {false}; // out of the aircraft

scopeName "main";

{
 if ((getUserMFDValue hct_vehicle) # _x > MFD_PAGE_FLIR - 0.99 && (getUserMFDValue hct_vehicle) # _x < MFD_PAGE_FLIR + 0.99) then {
   true breakOut "main";
 };
} count [MFD_1_PAGE_INDEX, MFD_2_PAGE_INDEX, MFD_3_PAGE_INDEX, MFD_4_PAGE_INDEX];

false
