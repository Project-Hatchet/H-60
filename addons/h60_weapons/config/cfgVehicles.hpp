class CfgVehicles {
    class Helicopter_Base_F;
    class Helicopter_Base_H: Helicopter_Base_F {
        class hct_driver;
        class hct_copilot;
    }; // Helicopter_Base_H
    class Heli_Transport_01_base_F: Helicopter_Base_H {
        class hct_driver: hct_driver {
            class interaction;
            class modules;
        }; // hct_driver
        class hct_copilot: hct_copilot {
            class interaction;
            class modules;
        }; // hct_copilot
        class MFD;
    }; // Heli_Transport_01_base_F
    class hct_H60_base: Heli_Transport_01_base_F {
        class hct_driver: hct_driver {
            class modules: modules {
                class weapons {
                    startOnEnter = 1;
                }; // weapons
            }; // modules
        }; // hct_driver
        class hct_copilot: hct_copilot {
            class modules: modules {
                class weapons {
                    startOnEnter = 1;
                }; // weapons
            }; // modules
        }; // hct_driver
    }; // hct_H60_base
    class Boat_F;
    class hct_pylon: Boat_F {
        //simulation = "car";
        scope = 1;
        simulation = "shipX";
        safeDepth = 20;
        ace_refuel_canReceive = 0;
        ace_cargo_space = 0;
        ace_cargo_hasCargo = 0;
        // ACRE 2.6.0 Compatibility
        acre_hasInfantryPhone = 0;
        class AcreRacks {};
        class AcreIntercoms {};
        armor = 1000000;
        author = "Project Hatchet Studios";
        cargoAction[] = {"ChopperLight_CB_static_H"};
        memoryPointsGetInCargo = "pos cargo";
        memoryPointsGetInCargoDir = "pos cargo dir";
        preciseGetInOut = 1;
        cost = 0;
        displayName = "$STR_hct_h60_weapons_Pylon";
        fuelCapacity = 0;
        hasDriver = "false";
        hasGunner = "false";
        hasCommander = "false";
        faction = "BLU_F";
        category = "Air";
        side = 1;
        editorSubcategory = "hct_h60";
        hullDamageCauseExplosion = 0;
        icon = "z\vtx\addons\uh60_hoist\data\ui\iconHook.paa";
        picture = "z\vtx\addons\uh60_hoist\data\ui\vtx_hook_ca.paa";
        mapSize = 0.5;
        mass = 100;
        maximumLoad = 0;
        model = "z\vtx\addons\uh60_weapons\pylon.p3d";
        //slingLoadCargoMemoryPoints[] = {"sling_point"}; // Don't make slingable
        transportSoldier=1;

        class AnimationSources {};
        class CargoTurret {};
        class Components {
            class TransportPylonsComponent {
                uiPicture = "z\vtx\addons\MH60M\Data\UI\vtx_mh60m_dap_3den_ca.paa";
                class pylons {
                    class pylons1 {
                        attachment = "";
                        bay = -1;
                        hardpoints[] = {"HCT_ST_L", "HCT_ST_R", "HCT_ST_OUTBOARD", "HCT_ST_POD", "HCT_ST_ZONE_A"};
                        maxweight = 1000;
                        mirroredMissilePos = 0;
                        priority = 1;
                        turret[] = {-1};
                        UIposition[] = {0.32,0.28};
                    };
                };
            };
        };
        class CommanderOptics {};
        class DestructionEffects {};
        class Reflectors {};
        class TransportItems {};
        class Turrets {};
    };
}; // CfgVehicles
