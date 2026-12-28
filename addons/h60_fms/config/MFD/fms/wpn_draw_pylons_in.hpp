TEXT_FMS_L(STA1_LBL,FMS_MARGIN_L,FMS_Y1)
	source = "pylonMagazineNameShort";
  sourceIndex = 1;
  sourceScale = 1;
}; // STA1_LBL
TEXT_FMS_L(STA1_AMMO,FMS_MARGIN_L,FMS_Y12)
	source = "pylonAmmo";
  sourceIndex = 1;
  sourceScale = 1;
}; // STA1_AMMO
class Sta1_sel {
  condition = "pylonSelected1";
  GROUP_STATION_SELECTED_BLINK;

  TEXT_FMS_L(STA1_LBL,FMS_MARGIN_L,FMS_Y1)
    source = "pylonMagazineNameShort";
    sourceIndex = 1;
    sourceScale = 1;
  }; // STA1_LBL
  TEXT_FMS_L(STA1_AMMO,FMS_MARGIN_L,FMS_Y12)
    source = "pylonAmmo";
    sourceIndex = 1;
    sourceScale = 1;
  }; // STA1_AMMO
};

TEXT_FMS_R(STA2_LBL,FMS_MARGIN_R,FMS_Y1)
	source = "pylonMagazineNameShort";
  sourceIndex = 2;
  sourceScale = 1;
}; // STA2_LBL
TEXT_FMS_R(STA2_AMMO,FMS_MARGIN_R,FMS_Y12)
	source = "pylonAmmo";
  sourceIndex = 2;
  sourceScale = 1;
}; // STA2_AMMO
class Sta2_sel {
  condition = "pylonSelected2";
  GROUP_STATION_SELECTED_BLINK;
  TEXT_FMS_R(STA2_LBL,FMS_MARGIN_R,FMS_Y1)
    source = "pylonMagazineNameShort";
    sourceIndex = 2;
    sourceScale = 1;
  }; // STA2_LBL
  TEXT_FMS_R(STA2_AMMO,FMS_MARGIN_R,FMS_Y12)
    source = "pylonAmmo";
    sourceIndex = 2;
    sourceScale = 1;
  }; // STA2_AMMO
};

// Rocket zones B (slots 3/4) and E (5/6), below their station and shown only while they hold
// rounds. FMS_PYLONS_2 is the DAP's page.
#define FMS_ZONE(SLOT,ALIGN,MARGIN,Y_LBL,Y_AMMO) \
class Zone##SLOT { \
  condition = QUOTE(pylonAmmo##SLOT > 0); \
  TEXT_FMS_SCALED(LBL,MARGIN,Y_LBL,0.065,ALIGN) \
    source = "pylonMagazineNameShort"; \
    sourceIndex = SLOT; \
    sourceScale = 1; \
  }; \
  TEXT_FMS_SCALED(AMMO,MARGIN,Y_AMMO,0.065,ALIGN) \
    source = "pylonAmmo"; \
    sourceIndex = SLOT; \
    sourceScale = 1; \
  }; \
  class Sel { \
    condition = QUOTE(pylonSelected##SLOT); \
    GROUP_STATION_SELECTED_BLINK; \
    TEXT_FMS_SCALED(LBL,MARGIN,Y_LBL,0.065,ALIGN) \
      source = "pylonMagazineNameShort"; \
      sourceIndex = SLOT; \
      sourceScale = 1; \
    }; \
    TEXT_FMS_SCALED(AMMO,MARGIN,Y_AMMO,0.065,ALIGN) \
      source = "pylonAmmo"; \
      sourceIndex = SLOT; \
      sourceScale = 1; \
    }; \
  }; \
}
FMS_ZONE(3,"right",FMS_MARGIN_L,FMS_Y2,FMS_Y22);
FMS_ZONE(4,"left",FMS_MARGIN_R,FMS_Y2,FMS_Y22);
FMS_ZONE(5,"right",FMS_MARGIN_L,FMS_Y3,FMS_Y32);
FMS_ZONE(6,"left",FMS_MARGIN_R,FMS_Y3,FMS_Y32);
#undef FMS_ZONE
