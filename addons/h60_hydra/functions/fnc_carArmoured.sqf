/* ----------------------------------------------------------------------------
Function: hct_h60_hydra_fnc_carArmoured
Description: Whether a car keeps fragments out. Trucks do not, although they
    have as much armor in their config as armoured cars.
Parameters: _veh - the car
Returns: True if it does
Author: Snow(Dryden)
---------------------------------------------------------------------------- */
#include "\z\vtx\addons\h60_hydra\hydraConstants.hpp"
params ["_veh"];

!(_veh isKindOf "Truck_F") && {getNumber (configOf _veh >> "armor") >= HYDRA_VEHICLE_ARMOURED}
