// Rocket motor effect in flight, from the AH-64D (fza_hydraEffect).
class hct_hydraEffect {
    class motorLight {
        simulation = "light";
        type = "RocketLight";
        position[] = {0,0,0};
        intensity = 0.01;
        interval = 1;
        lifeTime = 1;
    };
    class heatblur {
        simulation = "particles";
        type = "hct_hydraHeatBlur";
        lifeTime = 0.5;
    };
    class trailSmoke {
        simulation = "particles";
        type = "hct_hydraTrailSmoke";
        position[] = {0,0,0};
        intensity = 0.005;
        interval = 1;
        lifeTime = 1;
    };
};
