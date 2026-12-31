// Takes off rockets in zones B and E that have no zone A pod, in the mission itself. Changing one
// aircraft's attributes, and opening a mission, are handled in XEH_preInit.sqf: onMissionLoad runs
// before the functions exist.
class Cfg3DEN {
    class EventHandlers {
        class ADDON {
            onMissionSave = "[] call hct_h60_hydra_fnc_edenZones";
            onMissionAutosave = "[] call hct_h60_hydra_fnc_edenZones";
            onBeforeMissionPreview = "[] call hct_h60_hydra_fnc_edenZones";
        };
    };
};
