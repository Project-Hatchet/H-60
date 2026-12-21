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

// Flechette rocket effects, from the AH-64D.
class hct_hydra_deploysmoke
{
    class MissileEffects1
    {
        simulation = "particles";
        type = "hct_hydra_redSmoke";
        position[] = {0,0,0};
        intensity = 1;
        interval = 1;
        lifeTime = 0.01;
    };
};

// A flechette's usual impact, with puffs around it for the flechettes that are not real. The game ignores inherited
// emitters, so each effect lists its own.
#define FLECHETTE_EMITTER(NAME,TYPE) class NAME {simulation = "particles"; type = TYPE; position[] = {0,0,0}; intensity = 1; interval = 1; lifeTime = 1;}
#define FLECHETTE_EMITTER_AT(NAME,TYPE,QUALITY) class NAME {simulation = "particles"; type = TYPE; position[] = {0,0,0}; qualityLevel = QUALITY; intensity = 1; interval = 1; lifeTime = 1;}
#define FLECHETTE_GROUND(DUST,DUST_LOW) \
    FLECHETTE_EMITTER_AT(ImpactDust1,DUST,2); \
    FLECHETTE_EMITTER_AT(ImpactDust1Med,DUST,1); \
    FLECHETTE_EMITTER_AT(ImpactDust1Low,DUST_LOW,0); \
    FLECHETTE_EMITTER(ImpactDustWater1,"ImpactDustWater2"); \
    FLECHETTE_EMITTER_AT(ImpactConcrete,"ImpactConcrete",2); \
    FLECHETTE_EMITTER_AT(ImpactConcreteMed,"ImpactConcrete",1)
#define FLECHETTE_PUFFS(PUFFS,PUFFS_LOW) \
    FLECHETTE_EMITTER_AT(Puffs,PUFFS,2); \
    FLECHETTE_EMITTER_AT(PuffsMed,PUFFS,1); \
    FLECHETTE_EMITTER_AT(PuffsLow,PUFFS_LOW,0)

class hct_hydra_flechetteSoft
{
    FLECHETTE_GROUND("ImpactDust2","ImpactDust2Low");
    FLECHETTE_EMITTER(ImpactEffectsSmall06,"ImpactSandSmoke2");
    FLECHETTE_PUFFS("hct_hydra_flechetteDust","hct_hydra_flechetteDustLow");
};
class hct_hydra_flechetteRed
{
    FLECHETTE_GROUND("ImpactDust2Red","ImpactDust2RedLow");
    FLECHETTE_EMITTER(ImpactEffectsSmall06,"ImpactSandSmoke2Red");
    FLECHETTE_PUFFS("hct_hydra_flechetteDustRed","hct_hydra_flechetteDustRedLow");
};
class hct_hydra_flechetteHard
{
    FLECHETTE_GROUND("ImpactDust2","ImpactDust2Low");
    FLECHETTE_PUFFS("hct_hydra_flechetteDust","hct_hydra_flechetteDustLow");
};
class hct_hydra_flechetteConcrete
{
    FLECHETTE_EMITTER(ImpactDust,"ImpactDustConcrete");
    FLECHETTE_EMITTER(ImpactDust2,"ImpactDustConcrete2");
    FLECHETTE_PUFFS("hct_hydra_flechetteDustGrey","hct_hydra_flechetteDustGreyLow");
};
class hct_hydra_flechetteBuilding
{
    FLECHETTE_EMITTER_AT(ImpactDust1,"ImpactDustPlaster",2);
    FLECHETTE_EMITTER_AT(ImpactDust1Med,"ImpactDustPlaster",1);
    FLECHETTE_EMITTER_AT(ImpactDust1Low,"ImpactDustPlasterLow",0);
    FLECHETTE_EMITTER_AT(ImpactConcreteWall01,"ImpactConcreteWall1",2);
    FLECHETTE_EMITTER_AT(ImpactConcreteWall02,"ImpactConcreteWall2",2);
    FLECHETTE_EMITTER_AT(ImpactConcreteWall02Med,"ImpactConcreteWall2",1);
    FLECHETTE_EMITTER_AT(ImpactConcreteWall03,"ImpactConcreteWall3",2);
    FLECHETTE_EMITTER_AT(ImpactConcreteWall03Med,"ImpactConcreteWall3",1);
    FLECHETTE_PUFFS("hct_hydra_flechetteDustGrey","hct_hydra_flechetteDustGreyLow");
};
