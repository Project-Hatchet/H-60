#include "\z\vtx\addons\uh60_ui\script_component.hpp"
/*
 * hct_h60_ui_fnc_perFrame
 *
 * runs the per frame updates of the ui
 *
 * params (array)[(object) vehicle, (SCALAR) frameTime]
 */

params ["_vehicle", "_frameTime"];

#include "uiDefines.hpp"

if !(hct_h60_ui_isViewInternal) exitWith {
    CTRL(4001123) ctrlSetText "";
    CTRL(4001123) ctrlCommit 0;
};

#define HELP_LABEL(MEMPOINT,LABEL) drawIcon3D ["\a3\ui_f\data\IGUI\Cfg\Cursors\selected_ca.paa",[0,1,0,1],_vehicle modelToWorldVisual (_vehicle selectionPosition MEMPOINT),1,1,0,LABEL,2,0.045,"RobotoCondensed","center",true];
#define HELP_LABEL_COND(MEMPOINT,LABEL,COND) drawIcon3D ["\a3\ui_f\data\IGUI\Cfg\Cursors\selected_ca.paa",(if(COND)then{[0,1,0,1]}else{[1,0,0,1]}),_vehicle modelToWorldVisual (_vehicle selectionPosition MEMPOINT),1,1,0,LABEL,2,0.045,"RobotoCondensed","center",true];

if (hct_h60_ui_helpEnabled) then {
    private _hasDoorgun = [_vehicle, "doorguns"] call hct_core_fnc_hasModule;
    if (!_hasDoorgun) then {
        drawIcon3D [
            "\z\ace\addons\interaction\ui\dot_ca.paa",
            [1,1,1,1],
            _vehicle modelToWorldVisual [0,5,-0.7],
            1,
            1,
            0,
            "",
            2,
            0.05
        ];

        HELP_LABEL_COND("b_batt1",localize "STR_hct_h60_ui_BatterySwitches",(_vehicle animationPhase "Switch_batt1" < 0.1))
        HELP_LABEL_COND("b_batt2","",(_vehicle animationPhase "Switch_batt2" < 0.1))
        HELP_LABEL("FMS_L_1",localize "STR_hct_h60_ui_FMS")
        HELP_LABEL("FMS_R_1",localize "STR_hct_h60_ui_FMS")
    };
};

if ((getUserMFDValue _vehicle # USERMFDV_ANVISHUDMODE) <= -1) exitWith {
    CTRL(4001123) ctrlSetText "";
    CTRL(4001123) ctrlCommit 0;
};
if !(player == driver _vehicle || player == _vehicle turretUnit [0]) exitWith {};

if (currentVisionMode player == 0 && !(hct_h60_flir_isInScriptedCamera || cameraView == "GUNNER")) then {
    CTRL(4001123) ctrlSetText "\z\vtx\addons\uh60_ui\data\hudOverlay.paa";
} else {
    CTRL(4001123) ctrlSetText "";
};
CTRL(4001123) ctrlCommit 0;
