// Particles of the rocket motor effect, from the AH-64D.
class CfgCloudlets {
    class Missile4;
    class ObjectDestructionRefract;
    class hct_hydraTrailSmoke: Missile4 {
        weight = 1;
        rubbing = 0.5;
        color[] = {{0.06,0.04,0.04,0.06}};
    };
    class hct_hydraHeatBlur: ObjectDestructionRefract {
        weight = 1;
        rubbing = 0;
        size[] = {0.25,0.5};
    };
};
