/*
 Used to handle which missile to fire, if any.
	[_vehicle, _weapon, _fireMode] call hct_h60_weapons_fnc_commandFireMissile
*/
params ["_vehicle"];

private _weapons = weapons _vehicle;

// The first of these carried is the one fired; made safe, nothing else goes in its place
{
	_x params ["_weapon", "_mode"];
	if (_weapon in _weapons) exitWith {
		if ([_vehicle, _weapon] call hct_h60_weapons_fnc_canFire) then {
			driver _vehicle forceWeaponFire [_weapon, _mode];
		};
	};
} forEach [
	["hct_hellfire_launcher", "hct_hellfire_launcher"],
	["hct_hellfire_launcher_N", "hct_hellfire_launcher_N"],
	["hct_apkws", "Medium_AI"]
];
