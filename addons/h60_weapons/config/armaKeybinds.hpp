class CfgUserActions
{
  class hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_FireLaserTOGGLE";
    tooltip = "$STR_hct_h60_weapons_HitThisKeyToToggleTheLaserDesignatorOnOff";
    onActivate = "[] call hct_h60_weapons_fnc_keyLaserDesignator;";		// _this is always true.
    onDeactivate = "";		// _this is always false.
    onAnalog = "";	// _this is the scalar analog value.
    analogChangeThreshold = 0.1; // Minimum change required to trigger the onAnalog EH (default: 0.01).
  };
  class hct_weapons_fireLaserHold : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_FireLaserHOLD";
    tooltip = "$STR_hct_h60_weapons_HoldThisKeyToActivateTheLaserDesignatorReleaseTo";
    onActivate = "[1] call hct_h60_weapons_fnc_keyLaserDesignator;";		// _this is always true.
    onDeactivate = "[0] call hct_h60_weapons_fnc_keyLaserDesignator;";		// _this is always false.
  };
  class hct_weapons_masterArm: hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_MasterArm";
    tooltip = "$STR_hct_h60_weapons_ToggleBetweenSafeAndArm";
    onActivate = "call hct_h60_weapons_fnc_keyMasterArm;";		// _this is always true.
  };
  class hct_weapons_fireSelected {
    displayName = "$STR_hct_h60_weapons_FireSelectedWeapon";
    tooltip = "$STR_hct_h60_weapons_FireTheWeaponCurrentlySelectedByThePilot";
    onActivate = "[true] call hct_h60_weapons_fnc_keyFireSelected;";		// _this is always true.
    onDeactivate = "[false] call hct_h60_weapons_fnc_keyFireSelected;";		// _this is always false.
    onAnalog = "";	// _this is the scalar analog value.
    analogChangeThreshold = 0.1; // Minimum change required to trigger the onAnalog EH (default: 0.01).
  };
  class hct_weapons_fireRocket : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_FireRockets";
    tooltip = "$STR_hct_h60_weapons_HitThisKeyToFireMentionedWeapon";
    onActivate = "[hct_vehicle, 'ROCKET', 'single'] call hct_h60_weapons_fnc_fireAndResetWeapon;";
  };
  class hct_weapons_wasLeft : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_WasLeft";
    tooltip = "$STR_hct_h60_weapons_WasSideInfo";
    onActivate = "['LEFT'] call hct_h60_weapons_fnc_keyWas;";		// _this is always true.
  };
  class hct_weapons_wasRight : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_WasRight";
    tooltip = "$STR_hct_h60_weapons_WasSideInfo";
    onActivate = "['RIGHT'] call hct_h60_weapons_fnc_keyWas;";		// _this is always true.
  };
  class hct_weapons_wasFore : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_WasFore";
    tooltip = "$STR_hct_h60_weapons_WasTypeInfo";
    onActivate = "['FORE'] call hct_h60_weapons_fnc_keyWas;";		// _this is always true.
  };
  class hct_weapons_wasAft : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_WasAft";
    tooltip = "$STR_hct_h60_weapons_WasTypeInfo";
    onActivate = "['AFT'] call hct_h60_weapons_fnc_keyWas;";		// _this is always true.
  };
  class hct_weapons_fireGun : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_FireGun";
    tooltip = "$STR_hct_h60_weapons_FireGunInfo";
    onActivate = "['GUN', true] call hct_h60_weapons_fnc_keyGunTrigger;";		// _this is always true.
    onDeactivate = "['GUN', false] call hct_h60_weapons_fnc_keyGunTrigger;";		// _this is always false.
  };
  class hct_weapons_fireMinis : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_FireMinis";
    tooltip = "$STR_hct_h60_weapons_FireMinisInfo";
    onActivate = "['MINI', true] call hct_h60_weapons_fnc_keyGunTrigger;";		// _this is always true.
    onDeactivate = "['MINI', false] call hct_h60_weapons_fnc_keyGunTrigger;";		// _this is always false.
  };
  class hct_weapons_fireMissile : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_FireMissile";
    tooltip = "$STR_hct_h60_weapons_HitThisButtonToFireAMissilePriority114K114NAPKWS";
    onActivate = "[hct_vehicle, 'MISSILE'] call hct_h60_weapons_fnc_fireAndResetWeapon;";
  };
  class hct_weapons_irLaser : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_IZLID";
    tooltip = "$STR_hct_h60_weapons_HitThisButtonToToggleTheIZLIDIRLaser";
    onActivate = "[] call hct_h60_weapons_fnc_keyIRLaser;";
  };
  class hct_weapons_irLaserHold : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_IZLIDHOLD";
    tooltip = "$STR_hct_h60_weapons_HoldThisButtonToActivateTheIZLIDIRLaserReleaseTo";
    onActivate = "[1] call hct_h60_weapons_fnc_keyIRLaser;";		// _this is always true.
    onDeactivate = "[0] call hct_h60_weapons_fnc_keyIRLaser;";		// _this is always false.
  };
  class hct_weapons_releaseChaff : hct_weapons_fireLaser {
    displayName = "$STR_hct_h60_weapons_DispenseChaff";
    tooltip = "$STR_hct_h60_weapons_DispenseChaffInfo";
    onActivate = "call hct_h60_weapons_fnc_keyChaff;";		// _this is always true.
  };
};
class CfgDefaultKeysPresets {};
class UserActionGroups
{
  class hct_keybinds_weapons {
    name = "H-60 Weapons"; // Display name of your category.
    isAddon = 1;
    group[] = { // in the order of their names in the controls menu
      "hct_weapons_releaseChaff",
      "hct_weapons_fireGun",
      "hct_weapons_fireLaserHold",
      "hct_weapons_fireLaser",
      "hct_weapons_fireMinis",
      "hct_weapons_fireMissile",
      "hct_weapons_fireRocket",
      "hct_weapons_fireSelected",
      "hct_weapons_irLaser",
      "hct_weapons_irLaserHold",
      "hct_weapons_masterArm",
      "hct_weapons_wasAft",
      "hct_weapons_wasFore",
      "hct_weapons_wasLeft",
      "hct_weapons_wasRight"
    }; // List of all actions inside this category.
  };
};
