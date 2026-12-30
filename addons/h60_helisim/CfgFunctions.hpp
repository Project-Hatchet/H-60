#define R recompile = 1

class CfgFunctions
{
    class hct_h60_helisim_project
    {
        tag = "hct_h60_helisim";
        //The bridge to HeliSim
        class functions {
            file = "\z\vtx\addons\uh60_helisim\functions";
            class setup           {R;};
            class perFrame        {R;};
        };
        //The H-60's own
        class custom {
            file = "\z\vtx\addons\uh60_helisim\functions\custom";
            class cockpitInteract {R;};
            class cockpitBind     {R;};
            class cockpitAllowed  {R;};
            class leverSpeed      {R;};
            class fmcInput        {R;};
            class fdKnob          {R;};
            class updateCockpit   {R;};
            class updateVisuals   {R;};
            class updateLimits    {R;};
            class updateBackupPump {R;};
            class erfsEmpty       {R;};
            class configDiff      {R;};
            class configCheck     {R;};
            class configStatus    {R;};
            class configRun       {R;};
            class configEdits     {R;};
            class configOthers    {R;};
            class configOnlyAdded {R;};
            class configArea      {R;};
        };
    };
};
