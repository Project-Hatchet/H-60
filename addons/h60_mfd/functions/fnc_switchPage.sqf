#include "script_component.hpp"
/*
 * hct_h60_mfd_fnc_switchPage
 *
 * handles the setup of the mfd system
 *
 * params (array)[(object) vehicle]
 */

params ["_vehicle", "_mfdIndex", "_pageIndex", "_propagate"];
#include "..\config\mfdDefines.hpp"

if ((_mfdIndex == MFD_1_PAGE_INDEX || _mfdIndex == MFD_4_PAGE_INDEX) && _pageIndex == MFD_PAGE_CCFS_MENU) exitWith {
  [localize "STR_hct_h60_mfd_CCFSOnlyOnMFD23"] call hct_h60_misc_fnc_hint;
};

if (_propagate) exitWith {
    if(hct_h60_devMode) then {systemChat "MFD MP Sync";};
    [_vehicle, _mfdIndex, _pageIndex, false] remoteExecCall ["hct_h60_mfd_fnc_switchPage", crew _vehicle];
    if (hct_h60_devMode) then {diag_log "switchPage mfd";};
};

_vehicle setUserMFDValue [_mfdIndex, _pageIndex];

private _slingCam = false;
// The one material for every picture on an MFD face: emissive, no specular, no reflection.
// The FLIR video used the stock electronics_screens.rvmat, a glossy material whose
// reflection streaked the image as the view moved - and as the TAC branch never reset the
// overlay face's material, the streaks stayed over the map once FLIR had been opened.
#define SCREEN_MATERIAL "z\vtx\addons\uh60_mfd\data\Emmisive\Emmisive_2.rvmat"

switch (true) do {
    case (_pageIndex > MFD_PAGE_TAC - 0.01 && _pageIndex < MFD_PAGE_TAC + 0.99): {
        private _texture = [_vehicle, _mfdIndex] call hct_h60_mfd_fnc_tac_getMapTexture;
        _vehicle setObjectTextureGlobal [MAP_SELECTION(_mfdIndex), _texture];
        _vehicle setObjectMaterialGlobal [MAP_SELECTION(_mfdIndex), SCREEN_MATERIAL];
        _vehicle setObjectTextureGlobal [MFD_OVERLAY(_mfdIndex), "z\vtx\addons\uh60_mfd\data\Overlay_ca.paa"];
        _vehicle setObjectMaterialGlobal [MFD_OVERLAY(_mfdIndex), SCREEN_MATERIAL];
    };
    case (_pageIndex > MFD_PAGE_FLIR - 0.99 && _pageIndex < MFD_PAGE_FLIR + 0.99): {
      if ((_vehicle animationSourcePhase "FLIR_HIDE") == 1 && {(_vehicle animationSourcePhase "HH60GFlir_show") == 0}) exitWith {
        _slingCam = true;
        _vehicle setObjectTextureGlobal [MFD_OVERLAY(_mfdIndex), ["texture"] call hct_h60_mfd_fnc_flirVideo];
        _vehicle setObjectMaterialGlobal [MFD_OVERLAY(_mfdIndex), SCREEN_MATERIAL];
      };
      if (_vehicle getVariable ["hct_h60_flir_stowed", true]) then {
        _vehicle setUserMFDValue [_mfdIndex, FLIR_MODE_STOWED];
        // Stowed from the FMS while the video was up: take it off the screen and stop the feed
        _vehicle setObjectTexture [MFD_OVERLAY(_mfdIndex), ""];
        _vehicle setObjectMaterial [MFD_OVERLAY(_mfdIndex), ""];
        if (!hct_h60_flir_isInScriptedCamera) then {[_vehicle] call hct_h60_flir_fnc_pipStop};
      } else {
        // Never gets to here currently
        _vehicle setObjectTexture [MFD_OVERLAY(_mfdIndex), ["texture"] call hct_h60_mfd_fnc_flirVideo]; // the feed at this client's aspect
        _vehicle setObjectMaterial [MFD_OVERLAY(_mfdIndex), SCREEN_MATERIAL];
        if (isNil "hct_h60_flir_controllable" || {!hct_h60_flir_controllable}) then {
          _slingCam = true;
        } else {
          [_vehicle] call hct_h60_flir_fnc_pipStart;
          "hct_h60_flir_feed" setPiPEffect hct_h60_flir_pipEffect;
        };
      };
    };
    case (MFD_PAGE_IVHMS == _pageIndex): {
        [_vehicle] call hct_h60_mfd_fnc_ivhms;
    };
    case (MFD_PAGE_JVMF == _pageIndex): {
        [_vehicle, "NEW JVMF MSG"] call hct_h60_cas_fnc_removeCautionAdvisory;
        [_vehicle, "NEW JVMF REPLY"] call hct_h60_cas_fnc_removeCautionAdvisory;
    };
    default {
      _vehicle setObjectTextureGlobal [MAP_SELECTION(_mfdIndex), ""];
      _vehicle setObjectTextureGlobal [MFD_OVERLAY(_mfdIndex), ""];
      _vehicle setObjectMaterialGlobal [MAP_SELECTION(_mfdIndex), ""];
      _vehicle setObjectMaterialGlobal [MFD_OVERLAY(_mfdIndex), ""];
    };
};

if (!(_pageIndex in [MFD_PAGE_IVHMS,MFD_PAGE_IVHMS_NUMS])) then {
    if (!hct_h60_mfd_allowText) then {
      for "_i" from USERMFDT_IVHMS_FRAMEWORK to USERMFDT_OVERLAY6 step 1 do { _vehicle setUserMFDText [_i, ""]; };
      // The JVMF lines it borrowed too: with no messages nothing else would clear them
      for "_i" from USERMFDT_JVMF1 to USERMFDT_JVMF10 do { _vehicle setUserMFDText [_i, ""]; };
    };
    hct_h60_mfd_allowText = true;
    {
        if ((getUserMFDValue _vehicle) # _x == MFD_PAGE_IVHMS) then {
            _vehicle setUserMFDValue [_x,[1,0,0,1] # _forEachIndex];
        };
    } forEach [MFD_1_PAGE_INDEX, MFD_2_PAGE_INDEX, MFD_3_PAGE_INDEX, MFD_4_PAGE_INDEX];
};

[_vehicle, _slingCam] call hct_h60_mfd_fnc_slingCam;

private _anyFLIROpened = false;
{
 if ((getUserMFDValue _vehicle) # _x > MFD_PAGE_FLIR - 0.99 && (getUserMFDValue _vehicle) # _x < MFD_PAGE_FLIR + 0.99) exitWith {_anyFLIROpened = true };
} forEach [MFD_1_PAGE_INDEX, MFD_2_PAGE_INDEX, MFD_3_PAGE_INDEX, MFD_4_PAGE_INDEX];

if (!_anyFLIROpened) then {[_vehicle] call hct_h60_flir_fnc_pipStop;};
