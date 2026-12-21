// Particles of the rocket motor effect, from the AH-64D.
class CfgCloudlets {
    class Missile4;
    class ObjectDestructionRefract;
    class Default;
    class ImpactDust2;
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
    // The flechette rocket, from the AH-64D: the red marker smoke at its burst, the dust of a rocket
    // body hitting the ground, and the dust puffs around a flechette impact.
    // One from each flechette as it is released, overlapping as one large puff
    class hct_hydra_redSmoke: Default
    {
        angleVar = 1;
        animationSpeed[] = {0.6,0.3};
        animationSpeedCoef = 1;
        circleRadius = 0;
        circleVelocity[] = {0,0,0};
        color[] = {{1,0.06,0.06,1},{1,0.08,0.08,0.8},{1,0.1,0.1,0.45},{1,0.1,0.1,0}};
        interval = 1;
        lifeTime = 8;
        lifeTimeVar = 1;
        moveVelocityVar[] = {0.3,0.3,0.3};
        particleFSNtieth = 16;
        particleFSIndex = 7;
        particleFSFrameCount = 48;
        particleFSLoop = 1;
        particleShape = "\A3\data_f\ParticleEffects\Universal\Universal";
        particleType = "Billboard";
        position[] = {0,0,0};
        positionVar[] = {2,2,2};
        randomDirectionIntensity = 0.2;
        randomDirectionIntensityVar = 0;
        randomDirectionPeriod = 0.1;
        randomDirectionPeriodVar = 0;
        rotationVelocity = 1;
        rotationVelocityVar = 20;
        rubbing = 0.05;
        size[] = {5,9,11,12};
        sizeCoef = 1;
        sizeVar = 0.3;
        timerPeriod = 1;
        volume = 1;
        weight = 1.2777;
    };
    // About 38 puffs, each within 4 m of the impact along the surface
    class hct_hydra_impactDust: hct_hydra_redSmoke
    {
        color[] = {{0.3,0.25,0.19,0.6},{0.32,0.27,0.21,0.4},{0.34,0.29,0.23,0.18},{0.34,0.29,0.23,0}};
        interval = 0.01;
        lifeTime = 5;
        lifeTimeVar = 0.5;
        moveVelocity[] = {0,2,0};
        moveVelocityVar[] = {1,1,1};
        positionVar[] = {1,0.4,1};
        size[] = {2,5,7,8};
    };
    class hct_hydra_flechetteDust: ImpactDust2
    {
        interval = 0.0025;
        lifeTime = "0.8 + (1.2 * dustness)";
        lifeTimeVar = 0.3;
        positionVar[] = {"4 * (1 - surfNormalX * surfNormalX)","4 * (1 - surfNormalY * surfNormalY)","4 * (1 - surfNormalZ * surfNormalZ)"};
        size[] = {0.35,1.3};
        sizeVar = 0.3;
        color[] =
        {
            {0.5,0.42,0.34,"(0.2 * dustness) + 0.6"},
            {0.5,0.42,0.34,"(0.2 * dustness) + 0.35"},
            {0.5,0.42,0.34,"(0.1 * dustness) + 0.12"},
            {0.5,0.42,0.34,0}
        };
    };
    class hct_hydra_flechetteDustLow: hct_hydra_flechetteDust
    {
        interval = 0.005;
    };
    class hct_hydra_flechetteDustRed: hct_hydra_flechetteDust
    {
        color[] =
        {
            {0.5,0.35,0.21,"(0.2 * dustness) + 0.6"},
            {0.5,0.35,0.21,"(0.2 * dustness) + 0.35"},
            {0.5,0.35,0.21,"(0.1 * dustness) + 0.12"},
            {0.5,0.35,0.21,0}
        };
    };
    class hct_hydra_flechetteDustRedLow: hct_hydra_flechetteDustRed
    {
        interval = 0.005;
    };
    class hct_hydra_flechetteDustGrey: hct_hydra_flechetteDust
    {
        lifeTime = 1;
        color[] = {{0.33,0.33,0.35,0.5},{0.33,0.33,0.35,0.28},{0.33,0.33,0.35,0.1},{0.33,0.33,0.35,0}};
    };
    class hct_hydra_flechetteDustGreyLow: hct_hydra_flechetteDustGrey
    {
        interval = 0.005;
    };
};
