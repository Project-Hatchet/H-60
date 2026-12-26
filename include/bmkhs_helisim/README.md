# HeliSim Core headers - vendored copy

A copy of the HeliSim Core headers `h60_helisim` includes, committed so the H-60 builds
with nothing but `hemtt build` - no submodule, no junction, no setup step. HEMTT resolves
`\bmkhs_helisim\...` from this `include\` folder, beside `x\cba` and `z\ace`.

**Matches HeliSim Core 1.6.2.0,** and requires it: the cyclic's lift tables, the stabilator table's speeds, the keys' rates and the hub's ground effect are read by 1.6.2.0 and not before.

**Do not edit these files here.** Change them in HeliSim Core, then copy them back over.
The procedure is in HeliSim Core's `docs/AIRCRAFT_GUIDE.md` under
"Building your mod against Core's headers".

**After copying new headers in**, refresh the list of Core names CI checks the pack against,
from the same Core commit, and commit it with the headers:

    python tools/core_names.py refresh <path to HeliSim Core checkout>

| Header | Included by |
|---|---|
| `fmOverride.hpp` | `addons/h60_helisim/config/cfgVehicles.hpp` - the flight model override block |
| `hitPoints.hpp` | `addons/h60_helisim/config/cfgVehicles.hpp` - `BMKHS_HITPOINT` for the hitpoint declarations |
| `functions/core/core.hpp` | `addons/h60_helisim/functions/custom/fn_updateCockpit.sqf`, `addons/h60_helisim/functions/custom/fn_updateLimits.sqf`, `addons/h60_flir/functions/fnc_updateUIValues.sqf` - Core's unit conversions, for the readouts |
| `controlMacros.hpp` | `addons/h60_helisim/config/CfgUserActions.hpp` - keybind row macros (`BMKHS_CONTROL` is redefined there for Addon Builder, see `docs/HELISIM_TODO.md`) |
