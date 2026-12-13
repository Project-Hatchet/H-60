# WP4 proof - the base names no system function

Branch `restructure/base-to-leaf`, cut from Main `227237c`. Compared against the baseline at
`1cd27c3` (see `baseline-1cd27c3.md`); the commits between the two change docs and tooling
only, nothing under `addons/`.

## What moved

The Hatchet interaction config of the base aircraft left `h60_config` whole and became a new
addon, `h60_hatchet`, the shape of the AH-64D's `fza_ah64_hatchet` (ruling R8). With it went
all 70 references the base made to functions of other addons.

| Now in | Content |
|---|---|
| `h60_hatchet/components/cockpit/CfgHelp.hpp` | Help-mode points |
| `h60_hatchet/components/cockpit/CfgStartUp.hpp` | Overhead and lower console: lights, electrical, fuel, engines, rotor and parking brake |
| `h60_hatchet/components/cockpit/CfgMisc.hpp` | Flight director panel, panel light knobs, wipers, Move To Cabin |
| `h60_hatchet/components/cockpit/CfgStores.hpp` | Jettison All Stores, the MFD bezel container |
| `h60_hatchet/components/cabin/CfgDoors.hpp` | Cabin doors, Move To Cockpit |
| `h60_hatchet/components/cfgHatchet.hpp` | The switch macros |

`h60_config` keeps the three seat classes and the pilots' module list. The text of every
interaction point is moved verbatim.

Load order, set by `requiredAddons` and proved in game (below): `h60_fms`, `h60_mfd`,
`h60_anvishud`, `h60_cas` and `h60_misc` require `hct_h60_hatchet`, because they add points
to lists it declares. `h60_mfd` requires `h60_fms`, `h60_anvishud` requires `h60_mfd`, and
`h60_cas` and `h60_weapons` require `h60_anvishud`: these pin the order the systems add
their interaction points and Hatchet modules in to the order Main had.

One exception: the two Eden attribute expressions that call `h60_misc` (door numbers, folded
blades) stay in `h60_config`, exempted by name in the `base-layering` check. See the first
in-game run below.

## Offline proof

```
hemtt build                                                   # 29 PBOs
python tools/config_flatten.py dump .hemttout/build tools/config_dump/dumps/phase4-wp4
python tools/config_flatten.py compare tools/config_dump/dumps/phase4-baseline-1cd27c3 tools/config_dump/dumps/phase4-wp4
```

Result: the only differences are in `CfgPatches` - the new `hct_h60_hatchet` entry and the
added `requiredAddons` edge on the five addons above. With `--ignore-patches`: **0 differing
files**. Every vehicle class resolves to the same properties, the same values and the same
`classOrder`, so the interaction list of every variant is unchanged in content and in order.
`hct_h60_hatchet` loads directly after the base and before every addon that extends the lists.

`hemtt check --pedantic`: 0 warnings. `tools/validate_tree.py`: passes, including the new
`base-layering` check that keeps the base free of system function names.

## In-game proof

`tools/config_dump` (the authority), game 2.22.154089, same mod list for every capture
(CBA, ACE, Hatchet Framework, HeliSim Core DEV). Baseline: Main `227237c`, 569,691 lines.

| Run | Result against Main |
|---|---|
| 1, as first built | **Two differences.** `Attributes` on every variant lost `ace_markinglaser_enabled`: re-opening the base's `Attributes` from `h60_misc` changed its parent (RPT: `Updating base class 'Attributes'->'Attributes'`). And the systems loaded in a different order: `cas` ahead of `FMS` and the MFD points in the interaction list, `anvishud` ahead of `fms` and `mfd` in the module list. The offline tool had predicted neither |
| 2, Eden expressions back in the base, order pinned (fms, mfd, anvishud, cas) | Attributes and interaction lists identical. One difference left: `weapons` ahead of `anvishud` in the module list |
| 3, `h60_weapons` requires `h60_anvishud` | **Identical.** All 21 files match line for line (569,691 lines); only the run time in `_meta` differs. The RPT's `Updating base class` lines are the same 17 as Main's. No script errors |

Lesson for the next structural change: `config_flatten`'s load order is a model. A new
`requiredAddons` edge can reorder addons in game in ways it does not predict, so an order
claim needs the in-game dump.

Cockpit pass (Riverman, run 1 build): switches, flight director panel, cabin doors, seat
moves, Eden attributes and jettison worked. Not repeated on the run 3 build, whose config is
identical to Main's.
