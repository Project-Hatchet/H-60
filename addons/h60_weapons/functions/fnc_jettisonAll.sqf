/*
 * hct_h60_weapons_fnc_jettisonAll
 *
 * Jettisons the store on each station (not the M230 chain guns): it is moved to a
 * falling dummy that drops after a short random delay. A zoned rocket pod goes as
 * one: the dummy carries zone A, which is the pod, and zones B and E are emptied.
 * Called from the cockpit JETT button.
 *
 * params: none (acts on hct_vehicle)
 */

private _vehicle = missionNamespace getVariable ["hct_vehicle", objNull];
if (isNull _vehicle) exitWith {};

private _magazines = getPylonMagazines _vehicle;
{
	_x params ["_slots", "_position"];
	private _pylon = _slots # 0;
	// airframes with fewer pylons simply have nothing at the higher indices
	private _magazine = _magazines param [_pylon - 1, ""];
	if (_magazine != "" && {!(_magazine in ["HCT_M230_Chaingun_R", "HCT_M230_Chaingun_L"])}) then {
		private _ammo = _vehicle ammoOnPylon _pylon;
		private _pylonDummy = "hct_pylon" createVehicle [0,0,0];
		_pylonDummy setPylonLoadout [1, _magazine, false, []];
		_pylonDummy setAmmoOnPylon [1, _ammo];
		_pylonDummy attachTo [_vehicle, _position];
		_pylonDummy disableCollisionWith _vehicle;
		_pylonDummy allowDamage false;
		{
			if ((_magazines param [_x - 1, ""]) != "") then {_vehicle setPylonLoadout [_x, "", false, []]};
		} forEach _slots;
		// release after a random delay (was a spawned script with sleep per store)
		[{
			params ["_dummy"];
			if (isNull _dummy) exitWith {};
			detach _dummy;
			_dummy addTorque [-5 + random 10, -5 + random 10, -5 + random 10];
			// jettisoned stores used to stay in the world for the rest of the mission
			[{deleteVehicle _this}, _dummy, 300] call CBA_fnc_waitAndExecute;
		}, [_pylonDummy], random 2] call CBA_fnc_waitAndExecute;
	};
} forEach [
	// slots of rocket zones A, B and E; any other store is in the first
	[[1, 3, 5], [-2, 2.4, -1.4]],
	[[2, 4, 6], [ 2, 2.4, -1.4]]
];
