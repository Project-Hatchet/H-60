/*
 * hct_h60_weapons_fnc_getWeaponKey
 *
 * Which line of the FMS WEAPONS page a weapon class belongs to: "ROCKETS", "GUN", "HELLFIRE",
 * "MINI" (the DAP's fixed miniguns), or "" for anything else.
 *
 * params [(string) weapon class]
 */

params [["_weapon", ""]];

private _cfg = configFile >> "CfgWeapons";
switch (true) do {
	// first: the Hellfire launchers descend from Arma's rocket pods too
	case (_weapon isKindOf ["ace_hellfire_launcher", _cfg] || {_weapon isKindOf ["ace_hellfire_launcher_N", _cfg]}): {"HELLFIRE"};
	case (_weapon isKindOf ["hct_chaingun_hedp", _cfg]): {"GUN"};
	case (_weapon isKindOf ["hct_MH60M_M134_minigun", _cfg]): {"MINI"};
	case (_weapon isKindOf ["RocketPods", _cfg]): {"ROCKETS"};
	default {""};
};
