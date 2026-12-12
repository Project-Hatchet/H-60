# Phase 4 baseline - Main `1cd27c3`

The config every structural Phase 4 PR (WP4 above all) is compared against. Taken on
2026-12-12, after #672 (HeliSim Core 1.6), #673 (Phase 4 tidy) and #674 merged.

| | |
|---|---|
| Commit | `1cd27c3` on Main |
| Build | `hemtt build` (HEMTT 1.22.0), 28 PBOs |
| Dump | `python tools/config_flatten.py dump .hemttout/build tools/config_dump/dumps/phase4-baseline-1cd27c3` |
| Result | 28 configs merged, 477 class files, 110 MB |
| Fingerprint | SHA-256 over every file name and content, name-sorted: `698338ff3e12d30d0630ccb85ea11aad611f656a2b83161e449a30e30987a837` |

The dump itself is not committed (`tools/config_dump/dumps/` is ignored, as in Phases 1
to 3). To rebuild it: check out `1cd27c3`, run the two commands above, and confirm the
fingerprint.

Load order the dump resolved (it decides the order of the Hatchet interaction list):

```
hct_h60_main  hct_h60_stretcher  hct_uh60  hct_h60_config  hct_h60_aar  hct_h60_ace_viv
hct_h60_anvishud  hct_h60_cas  hct_h60_fms  hct_h60_hoist  hct_h60_mfd  hct_h60_jvmf
hct_h60_misc  hct_h60_ui  hct_h60_doorguns  hct_h60_sounds  hct_h60_weapons  hct_h60_flir
hct_hh60  hct_mh60m  hct_h60_air_control  hct_mh60s  hct_s70i  hct_uh60m  hct_h60_acre
hct_h60_helisim  hct_h60_ground  hct_h60_compat_vtx
```

This is the offline proxy. The in-game dump (`tools/config_dump`) is still the authority
and has not been taken for this commit; take it before WP4 is merged.
