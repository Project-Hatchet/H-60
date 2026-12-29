/*
 * hct_h60_weapons_fnc_getStoreLines
 *
 * Text of a weapon's FMS page: six lines, left and right station in turn, top row first.
 * Rockets: type and rounds left in zones A, B and E. Gun and Hellfire: store, then rounds left.
 * Miniguns: that gun's rounds left on the first line.
 *
 * params [(object) vehicle, (string) "ROCKETS" | "GUN" | "HELLFIRE" | "MINIL" | "MINIR"]
 */

params ["_vehicle", "_page"];

private _lines = ["", "", "", "", "", ""];

if (_page in ["MINIL", "MINIR"]) exitWith {
	private _isLeft = _page == "MINIL";
	private _rounds = if ("hct_MH60M_M134_minigun" in (_vehicle weaponsTurret [-1])) then {
		// The DAP's two guns fire in turn from one belt: each gun's share is half of it
		private _belt = _vehicle magazineTurretAmmo ["5000Rnd_762x51_Belt", [-1]];
		[floor (_belt / 2), ceil (_belt / 2)] select _isLeft
	} else {
		_vehicle magazineTurretAmmo ["hct_2000Rnd_65x39_Belt_Tracer_Red", [[2], [1]] select _isLeft]
	};
	_lines set [0, str (_rounds max 0)];
	_lines
};

{
	if (_x == "" || {_forEachIndex > 5}) then {continue};
	private _cfg = configFile >> "CfgMagazines" >> _x;
	if ((getText (_cfg >> "pylonWeapon") call hct_h60_weapons_fnc_getWeaponKey) != _page) then {continue};

	private _name = getText (_cfg >> "displayNameShort");
	private _rounds = (_vehicle ammoOnPylon (_forEachIndex + 1)) max 0;
	if (_page == "ROCKETS") then {
		_lines set [_forEachIndex, format ["%1 %2", _name, _rounds]];
	} else {
		private _side = _forEachIndex % 2;
		_lines set [_side, _name];
		_lines set [_side + 2, str _rounds];
	};
} forEach getPylonMagazines _vehicle;

_lines
