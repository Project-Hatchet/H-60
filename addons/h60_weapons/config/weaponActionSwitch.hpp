// The weapon action switch with nothing selected (fnc_ehWas), as on the AH-64D. It takes no
// magazine, so it can never fire. An aircraft with this weapon has the switch: keep it last in
// weapons[], as the game starts on the first one and an AI pilot has no use for it.
// Included inside CfgWeapons (countermeasures.hpp): an addon opens that class once.
class CannonCore;
class hct_wpn_was: CannonCore {
    author = "Project Hatchet Studios";
    scope = 1;
    displayName = "$STR_hct_h60_weapons_Was";
    displayNameShort = "$STR_hct_h60_weapons_Was";
    magazines[] = {};
    muzzles[] = {"this"};
    modes[] = {"this"};
    cursor = "EmptyCursor";
    cursorAim = "EmptyCursor";
    cursorSize = 0;
    canLock = 0;
    ballisticsComputer = 0;
    drySound[] = {"", 0, 1};
    nameSound = "";
};
