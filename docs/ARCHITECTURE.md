# H-60 pack architecture

The pack is laid out as a **common base plus one PBO per airframe family**. Every
variant is a leaf. The pack's systems talk to aircraft only through the base class
and through config traits, never by variant name. `tools/validate_tree.py` enforces
the rules below in CI.

## Layers

```
h60_main            macros (script_macros.hpp), version, trait lookup (getTrait)
   │
uh60                shared assets: vtx_uh60.p3d, model.cfg, anims, fonts, every texture the p3d bakes in
h60_config          the common base: hct_H60_base, crew, shared turrets/parts/animation
   │                and texture sources, shared weapons, MASS_* (script_mass.hpp),
   │                variant scaffolds (config/variantExterns.hpp, variantBaseInherit.hpp)
   │
h60_hatchet         the cockpit: every Hatchet interaction point of the base aircraft (pilot
   │                seats and cabin), calling the systems' functions by name
   │
systems             h60_mfd, h60_fms, h60_flir, h60_weapons (+ h60_cannon, h60_hellfire, h60_hydra), h60_cas, h60_misc,
   │                h60_ground, h60_hoist, h60_doorguns, h60_anvishud, h60_jvmf, h60_ui,
   │                h60_sounds, h60_ace_viv, h60_stretcher
   │                → extend hct_H60_base only
   │
variants (leaves)   uh60m   hct_UH60M, hct_UH60M_SLICK, hct_UH60M_MEDEVAC
   │                s70i    hct_S70i
   │                hh60    hct_HH60              (+ HH-60G liveries)
   │                mh60m   hct_MH60M, _DAP (+ textures the p3d bakes in; hct_MH60M_DAP_MLASS is a hidden compat stub of the DAP)
   │                mh60s   4 hidden hct_MH60S classes
   │
HeliSim pack        h60_helisim - HeliSim Core's pack template, verbatim in shape: every
   │                BMKHS_HeliSim declaration, variant seats included → re-opens variants;
   │                loads after them
   │
optional compat     h60_acre, h60_aar, h60_air_control (skipWhenMissingDependencies)
                    → may re-open variants; they load after them
legacy names        h60_compat_vtx: old vtx_* CfgPatches, classnames and functions
```

PBOs come out as `hct_h60_<x>.pbo` for the core and systems, and as `hct_<airframe>.pbo`
for the airframes.

## Naming

- **Identifiers** use `PREFIX hct` and `COMPONENT` = the folder name: CfgPatches
  `hct_h60_mfd`, functions `hct_h60_mfd_fnc_x`, globals `hct_h60_mfd_x`, stringtable
  keys `STR_hct_h60_mfd_x`; airframes `hct_uh60m`, `hct_mh60m`, ...; classes `hct_*`
  (`hct_H60_base`, `hct_UH60M`). Every component starts with `h60_` (or is an airframe):
  the Hatchet framework already owns `hct_core`, `hct_interaction`, `hct_main`, `hct_util`.
- **File paths** keep the frozen `$PBOPREFIX$` `z\vtx\addons\<COMPONENT_PATH>`: the
  binarised models bake those paths in. Each `script_component.hpp` defines
  `COMPONENT_PATH` (its prefix leaf, e.g. `uh60_mfd`), and `h60_main/script_macros.hpp`
  points CBA's path macros (PREP, COMPILE_FILE, QPATHTOF) at it. Write absolute
  includes through the prefix: `\z\vtx\addons\uh60_config\...` is the `h60_config`
  folder. `PATHTOEF` is disabled (own-component paths only).
- `vtx` survives only in those paths, in `model.cfg` (keyed to `vtx_uh60.p3d`), in asset
  file names, and in the four Eden attribute `property` keys (`vtx_attribute_doorNumbers`,
  `vtx_attribute_markings`, `vtx_uh60_FoldRotorBlades`, `vtx_uh60_RemoveFuelProbe`):
  those are stored in mission.sqm, so renaming them would drop saved settings.
- **h60_compat_vtx** keeps pre-rename content loading: every old CfgPatches name, hidden
  `vtx_*` aliases of the placeable vehicles and units and of a few items and magazines,
  and the old function names pointing at the new functions. It does not cover every old
  weapon and magazine name, nor saved CBA settings: that one-time break was accepted for
  0.8.0. Generated once; add nothing to it.

## Rules

1. **One declaration per class.** A variant is declared and configured only inside its
   own PBO. That covers everything specific to it: turrets, MFD templates, liveries and
   its editor preview. The one exception is HeliSim: `h60_helisim` follows HeliSim Core's
   pack template (`docs/AIRCRAFT_GUIDE.md` in Core) exactly, so its layout, its
   `CfgFunctions` and every `BMKHS_HeliSim` declaration, the per-variant seats included,
   stay in the pack.
2. **Systems extend the base, not variants.** Re-open `hct_H60_base` with
   `class X: X` and forward-declare inner classes. Never re-open a populated container
   without them.
   **The cockpit is one addon.** `h60_hatchet` holds every Hatchet interaction point of
   the base aircraft, whole: where it is, how it animates, its label and sound, and the
   function it calls. It is the AH-64D's `fza_ah64_hatchet` shape. `h60_config` declares
   the seats (`hct_driver`, `hct_copilot`, `hct_cargo`) and their modules and names no
   function except its own and `h60_main`'s; the `base-layering` check enforces that.
   A new switch goes in `h60_hatchet/components/`, calling the owning system's function
   by name (a run-time call, no load edge). An addon that adds its own points to these
   lists (`h60_mfd`, `h60_cas`, `h60_fms`, `h60_anvishud`, `h60_misc`) requires
   `hct_h60_hatchet`, so the cockpit's points stay first in the list; the edges between
   those addons pin the order they add theirs in (fms, mfd, anvishud, cas). One recorded
   exception: the two Eden attribute expressions that call `h60_misc` stay in the base.
   Re-opening the base's `Attributes` class from another addon changed its parent in
   game and dropped the attribute ACE adds to it.
3. **No variant names in SQF.** Ask a trait instead:
   `HAS_TRAIT(_vehicle,"irLaser")` or `[_vehicle, "irLaser"] call hct_h60_main_fnc_getTrait`.
   For class-wide ACE actions or CBA class event handlers, register on
   `[trait] call hct_h60_main_fnc_getTraitClasses`. Use `QBASE_CLASS` for the base. The
   `variant-layering` check fails on any variant classname literal in SQF.
4. **Stable names.** CfgPatches classes, classnames, function names, CBA setting and
   keybind names and Eden attribute properties are what missions and players' saved
   settings refer to. Renaming one is a breaking change: give it a compatibility alias
   (as h60_compat_vtx does) and a changelog line. `$PBOPREFIX$` contents never change.
5. **Runtime calls need no load edge.** Every function is compiled at preInit.
   Add a `requiredAddons` edge only when config merge order matters. Check the effect
   first: load order also orders the Hatchet `modules` and `interaction` lists, and the
   first matching interaction point wins.
6. **Locality.** Broadcast (`setVariable [.., .., true]`, `animateSource` where local)
   only on change, and only from the aircraft's owner.
   **Reading HeliSim Core.** Core's published `bmkhs_*` names are its interface (Core
   `docs/AIRCRAFT_GUIDE.md`, "Reference - what Core publishes"). Read them plainly, with no
   default: `_heli getVariable "bmkhs_x"`. Core seeds every value it publishes when the
   aircraft initialises, so a missing one is a Core bug and a default would hide it. A
   default is right in two cases only: a value the reference marks *only if declared*, and
   code that can run before the aircraft is initialised (better: guard it on
   `bmkhs_initialised`). Do not read names on Core's "internal - do not read" list. CI
   checks every name against `tools/core_names.txt` (the `core-names` check).
   Older code outside `h60_helisim` still reads with defaults; remove them when you touch
   the file, not in bulk.
7. Inherited rules from upstream: `playerPosition = 1` stays on the vanilla
   `CargoTurret`, `GVAR(lockSeats)` stays in ace_viv, and `MASS_*` lives in
   `h60_config/script_mass.hpp`.
8. **MFD slots are claimed in one place.** `h60_main/script_macros.hpp` holds the slot
   sheet: `USERMFDV_*` for the values a script sets with `setUserMFDValue`, `USERMFDT_*`
   for the texts set with `setUserMFDText`. Scripts and MFD config use the name, never
   the number. To use a new slot, add a line to the sheet in the same PR. A slot that two
   pages share is written as a second name pointing at the first, with a comment saying
   why the share is safe. Both rows are `mfdMaxUserValues` long (set in `h60_anvishud`);
   every value slot is taken, so a new one means raising it. Two exceptions: a `userN`
   inside a condition string may stay a number as long as N is claimed (a name there puts
   a space into the string), and `h60_helisim` writes its slots by number with a comment.
   The `mfd-slots` check enforces all of this.

## Variant traits

These are declared on `hct_H60_base` (all default to 0) and set by variants:

| Trait | Meaning | Set by |
|---|---|---|
| `hct_trait_flirTurretAnimated` | FLIR ball follows the pilot camera | MH-60M family |
| `hct_trait_irLaser` | fixed-forward IZLID keybind | MH-60M family |
| `hct_trait_erfsService` | ERFS attach/remove ACE actions | MH-60M family |

To add a trait, give it a default on the base, set it in the variants that have it,
and read it with `GET_TRAIT`/`HAS_TRAIT`.

## Adding a variant

1. Create `addons/<name>/` containing `$PBOPREFIX$` (`z\vtx\addons\<name>`) and
   `addon.toml` (`ignore_pboprefix = true`). Add a `script_component.hpp` that includes
   main's macros and `\z\vtx\addons\uh60_config\script_mass.hpp`.
2. Make `config.cpp` a manifest: CfgPatches with `units[]` and
   `requiredAddons[] = {"hct_UH60", "hct_h60_config"}` plus any
   system whose templates it mounts, followed by `#include "config\cfgVehicles.hpp"`.
3. In `config/cfgVehicles.hpp`, include
   `\z\vtx\addons\uh60_config\config\variantExterns.hpp` at file scope and
   `...\variantBaseInherit.hpp` inside `class CfgVehicles`, then declare
   `class hct_<X>: hct_H60_base { ... }` with its traits.
4. Put variant-only textures and the preview in `<name>/data/`. Anything the shared
   p3d bakes in stays where it is.
5. Add the folder to `VARIANT_ADDONS` in `tools/validate_tree.py`.
6. Give it HeliSim seats in the pack: a `SEATS_<X>` macro in
   `h60_helisim/config/bmkhs_config/helisim_mass.hpp` (Core's `tools/seats.sqf` measures
   the arms), a `class hct_<X>: hct_H60_base { class BMKHS_HeliSim: BMKHS_HeliSim { SEATS_<X> }; };`
   line in `h60_helisim/config/cfgVehicles.hpp`, and the variant's CfgPatches class in the
   pack's `requiredAddons`.

## Verifying a change

- `hemtt check --pedantic`: the tree is at zero warnings and CI fails on any new one.
- `python tools/validate_tree.py` (CI `validate` job).
- `python tools/config_flatten.py dump <build> <out>` runs before and after, then
  `compare` checks inheritance-resolved config values offline. A restructure must
  show no value changes. This cannot see load order or a changed parent class.
- In game: `tools/config_dump` (the authority) and `tools/class_matrix.sqf` in the
  debug console, which spawns every variant and logs seats, turrets, pylons and mass.
  A change that adds a `requiredAddons` edge, or re-opens a base class from another
  addon, must be proved with the in-game dump compared against a build of Main
  (`docs/phase-4/proof/wp4-inversion.md` shows why and how).
- `hemtt launch minimal`, or `hemtt launch profiling` for performance work. Use
  `hemtt launch coredev` while Main needs a HeliSim Core version that is only on Core's
  DEV Workshop item.
