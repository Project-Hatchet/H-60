// Overhead and lower console: lights, electrical, fuel, engines, rotor and parking brake.
class startUp {
  class Lights_collision {
    positionType="static";
    position="b_lights_collision";
    label="Collision lights";
    radius=BTN_RADIUS_SWITCH;
    animation="Switch_lights_collision";
    animSpeed=0;
    animStates[] = {0.5, 1};
    animLabels[] = {"OFF", "ON"};
    animEnd="(_this # 0) setCollisionLight !(isCollisionLightOn (_this # 0))";
    clickSound="hct_Switch_Sound";
  }; // Lights_collision
  class Lights_position {
    positionType="static";
    position="b_lights_position";
    label="Position lights";
    radius=BTN_RADIUS_SWITCH;
    animation="Switch_lights_position";
    animSpeed=0;
    animStates[] = {0.5, 1};
    animLabels[] = {"OFF", "ON"};
    animEnd="[_this # 0] call hct_h60_misc_fnc_toggleLights";
    clickSound="hct_Switch_Sound";
  }; // Lights_position
  class Lights_cockpit {
    positionType="static";
    position="b_lights_cockpit";
    label="Cockpit light";
    radius=BTN_RADIUS_SWITCH;
    animation="Switch_lights_cockpit";
    animSpeed=0;
    animStates[] = {0.5, 1};
    animLabels[] = {"OFF", "ON"};
    animEnd="[_this # 0] call hct_h60_misc_fnc_toggleLights";
    clickSound="hct_Switch_Sound";
  }; // Lights_position
  class fuelPump {
    positionType="static";
    position="b_fuelpump";
    label="Fuel Pump";
    radius=BTN_RADIUS_SWITCH;
    animation="Switch_fuelpump";
    animSpeed=0;
    animStates[] = {0.5, 0};
    animLabels[] = {"OFF", "APU BOOST"};
    animStart="[(_this # 0), 'fuelPump', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'fuelPump'] call hct_h60_helisim_fnc_cockpitAllowed";
    clickSound="hct_Switch_Sound";
  }; // fuelPump
  class apucont {
    positionType="static";
    position="b_apucont";
    label="APU CONT";
    radius=BTN_RADIUS_SWITCH;
    animation="Switch_apucont";
    animSpeed=0;
    animStates[] = {0.5, 0};
    animLabels[] = {"OFF", "ON"};
    animStart="[(_this # 0), 'apuBtn', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'apuBtn'] call hct_h60_helisim_fnc_cockpitAllowed";
    clickSound="hct_Switch_Sound_3";
  }; // apucont
  class b_airsce: apucont {
    position="b_airsce";
    label="AIR SCE";
    animation="Switch_airsce";
    animStates[] = {1, 0.5, 0};
    animLabels[] = {"ENG" ,"OFF", "APU"};
    clickSound="hct_Switch_Sound_3";
    animStart="[(_this # 0), 'airSource', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'airSource'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_airsce
  class b_batt1: apucont {
    position="b_batt1";
    label="NO.1 BATT";
    animation="Switch_batt1";
    animStart="[(_this # 0), 'batt1Switch', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'batt1Switch'] call hct_h60_helisim_fnc_cockpitAllowed";
    clickSound="hct_Switch_Sound_3";
  }; // b_batt1
  class b_batt2: b_batt1 {
    position="b_batt2";
    label="NO.2 BATT";
    animation="Switch_batt2";
    animStart="[(_this # 0), 'batt2Switch', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'batt2Switch'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_batt2
    SIMPLE_SWITCH(b_egi1,"button_egi1","NO.1 EGI","Switch_Egi1",1,0,"")
    SIMPLE_SWITCH(b_egi2,"button_egi2","NO.2 EGI","Switch_Egi2",1,0,"")
    SIMPLE_SWITCH(b_ralt_enable,"button_ralt_enable","RADAR ALTIMETER","Switch_Ralt_enable",1,0,"")
  class b_stbyinst: b_batt1 {
    position="b_stbyinst";
    label="STBY INST";
    animation="Switch_stbyinst";
    animLabels[] = {"OFF", "ARM"};
    animStart="[(_this # 0), 'stbyInst', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'stbyInst'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_stbyinst
  class b_fuelboostpump1: b_batt1 {
    position="b_fuelboostpump1";
    label="NO.1 FUEL BOOST PUMP";
    animation="Switch_fuelboostpump1";
    animEnd="";
    animStart="";
    interactionCondition="";
  }; // b_fuelboostpump1
  class b_fuelboostpump2: b_batt1 {
    position="b_fuelboostpump2";
    label="NO.2 FUEL BOOST PUMP";
    animation="Switch_fuelboostpump2";
    animEnd="";
    animStart="";
    interactionCondition="";
  }; // b_fuelboostpump2
  class b_gen1: b_batt1 {
    position="b_gen1";
    label="NO.1 GEN";
    animation="Switch_gen1";
    animStart="[(_this # 0), 'gen1Sw', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'gen1Sw'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_gen1
  class b_gen2: b_batt1 {
    position="b_gen2";
    label="NO.2 GEN";
    animation="Switch_gen2";
    animStart="[(_this # 0), 'gen2Sw', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'gen2Sw'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_gen2
  class b_apugen: b_batt1 {
    position="b_apugen";
    label="APU GEN";
    animation="Switch_apugen";
    animStart="[(_this # 0), 'apuGenSw', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'apuGenSw'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_apugen
  class b_fuelsys1 {
    positionType="anim";
    position="b_fuelsys1";
    label="NO.1 FUEL SYS";
    radius=0.035;
    animSpeed=1;
    animation="Lever_fuelsys1";
    animStates[] = {0,0.6,1};
    animLabels[] = {"OFF", "DIR","XFD"};
    animStart="[(_this # 0), 'eng1FuelSys', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'eng1FuelSys'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_fuelsys1
  class b_fuelsys2: b_fuelsys1 {
    position="b_fuelsys2";
    label="NO.2 FUEL SYS";
    animation="Lever_fuelsys2";
    animStart="[(_this # 0), 'eng2FuelSys', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'eng2FuelSys'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_fuelsys2
  class b_ignition {
    positionType="static";
    position="b_ignition";
    label="Engine Ignition";
    radius=0.045;
    animSpeed=5;
    animation="Switch_ignition";
    animStates[] = {0, 1};
    animLabels[] = {"OFF", "ON"};
    animStart="[(_this # 0), 'ignition', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'ignition'] call hct_h60_helisim_fnc_cockpitAllowed";
    clickSound = "hct_Key_Sound";
  }; // b_ignition
  class b_starter1 {
    positionType="anim";
    position="b_starter1";
    label="NO.1 Engine Starter";
    radius=0.025;
    buttonUp="[_this # 0, 'eng1StartSw', 1] call hct_h60_helisim_fnc_cockpitInteract";
    clickSound="hct_Switch_Sound";
  }; // b_starter1
  class b_starter2 {
    positionType="anim";
    position="b_starter2";
    label="NO.2 Engine Starter";
    radius=0.025;
    buttonUp="[_this # 0, 'eng2StartSw', 1] call hct_h60_helisim_fnc_cockpitInteract";
    clickSound="hct_Switch_Sound";
  }; // b_starter2
  class powerContRFM {
  class b_engpowercont1 {
    positionType="anim";
    position="b_engpowercont1";
    label="NO.1 ENG PCL";
    radius=0.035;
    animation="Lever_engpower1";
    animSpeed=0.0775;  //a Hatchet without animSpeedCode: (0.85 - 0.23) / leverTravelTime 8 s
    animSpeedCode="[_this, 0] call hct_h60_helisim_fnc_leverSpeed";   //to FLY over Core's leverTravelTime
    animStates[] = {0,0.23,0.85};
    animLabels[] = {"OFF","IDLE","FLY"};
    animStart="[(_this # 0), 'eng1PwrLvr', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'eng1PwrLvr'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_engpowercont1
  class b_engpowercont2: b_engpowercont1 {
    position="b_engpowercont2";
    label="NO.2 ENG PCL";
    animation="Lever_engpower2";
    animSpeedCode="[_this, 1] call hct_h60_helisim_fnc_leverSpeed";
    animStart="[(_this # 0), 'eng2PwrLvr', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'eng2PwrLvr'] call hct_h60_helisim_fnc_cockpitAllowed";
  }; // b_engpowercont2
  }; // powerContRFM
  class l_rotorbrake: b_airsce {
    clickSound="hct_RotorBrake_Sound";
    position="RotorBrake";
    positionType="anim";
    label="Rotor Brake";
    animation="Lever_RotorBrake";
    animStates[] = {0, 1};
    animLabels[] = {"OFF", "ON"};
    animStart="[(_this # 0), 'rotorBrake', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="[_this, 'rotorBrake'] call hct_h60_helisim_fnc_cockpitAllowed";
    radius=0.1;
    animSpeed=1;
  }; // l_rotorbrake
  class l_wheelbrake: b_airsce {
    clickSound="";
    position="handle_wheelbrake";
    positionType="anim";
    label="Parking Brake";
    animation="Handle_wheelbrake";
    animStates[] = {1, 0};
    animLabels[] = {"ON", "OFF"};
    animEnd="_this call hct_h60_ground_fnc_wheelBrakes;";
    animStart="[(_this # 0), 'parkBrake', (_this # 2)] call hct_h60_helisim_fnc_cockpitInteract";
    interactionCondition="";
    radius=0.1;
    animSpeed=3;
  }; // l_wheelbrake
}; // startUp
