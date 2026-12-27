# H-60 Improvement Plan

**Prepared:** 2026-08-16 · **Basis:** deep dives of the AH-64D Official Project repo (local clone @ `6babb893`, 2026-07-01) and the PGS MH-47G tree, plus a full audit of H-60 @ `Main` (`ceef447`, v0.7.7.4).
**Companion doc:** the "Snow game plan" (base-class consolidation) is folded in as Phase 1 *with corrections* — see §Phase 1; do not implement that file as written.
**Updated:** 2026-10-08 — status sweep after HeliSim arrived early.
**Updated:** 2026-12-27 — Stable 0.8.1 release. Last status sweep 2026-12-12 at Main `4e09ccf`. Phases 0 to 3 are complete, HeliSim is on Main, and Phase 4's structural work is done. The status table, the HeliSim note, and the Phase 2, 3 and 4 sections are refreshed; Phase 5 and 6 keep their original text with a status note.

**Reading older sections.** Sections written before 2026-11 use the names of their time. The `vtx` to `hct` rename (#668, ruled 2026-11-15) changed every identifier, and the addon folders were renamed: `vtx_H60_base` is now `hct_H60_base`, `uh60_config` is `h60_config`, `UH60` is `uh60`, `H60_SFX` is `h60_sounds`, `uh60_<x>` is `h60_<x>`. File paths inside the PBOs still read `z\vtx\addons\...`. `docs/ARCHITECTURE.md` describes the tree as it is now.

---

## Status at a glance (2026-12-12)

| Phase | Status | Where it shipped / lives |
|---|---|---|
| 0 — Correctness fixes | **Complete** | Stable 0.7.9 (2026-09-04) |
| 1 — Base-class consolidation + asset/config split | **Complete** | Stable 0.7.10 (2026-10-06): PRs #603, #607, #608, #609 and the tidy PR |
| HeliSim (unplanned, arrived 2026-10) | **Shipped** — #632 (2026-10-09), Core 1.6 (#672, 2026-12-12), pedal refit (#693) | Stable **0.8.0** (2026-12), requires HeliSim Core 1.6.1. Replaces the old engine, flight-director and flight-model addons and the vanilla flight model. Since #672, Core also owns ground contact and the wheels. See §HeliSim |
| 2 — Delete first | **Complete** (2026-10-09) | #637 case fixes, #638 dead files, #639 comment cleanup, #640 textures, merged into the HeliSim branch and carried to Main by #632. As-built record: `docs/phase-2/PHASE_2_PLAN.md` |
| 3 — HEMTT + CI | **Complete** | #651 to #662 (2026-10): HEMTT builds the pack, CI runs on Linux, `tools/validate_tree.py` runs in CI, dev and Stable builds use HEMTT. #667 (2026-11-14): changelog fragments. #668 (2026-12-10): the folder renames, the split into a common base plus one PBO per airframe, SCons retired, zero HEMTT warnings. `docs/phase-3/PHASE_3_PLAN.md` |
| 4 — Conventions | **Structural work complete** (2026-12-12). One optional item open: `remoteExec` to CBA events | Most of it arrived early in #668. Then #673 (tidy), the Core name check, and #675 (the cockpit moved into `h60_hatchet`). `docs/phase-4/PHASE_4_PLAN.md` |
| 5 — Systems | **Planning.** 5.1 superseded by HeliSim Core; 5.3 largely superseded; 5.4 half-shipped (hoist operator role #627/#630) | No detailed plan yet |
| 6 — Process & docs | Partly delivered along the way: `docs/ARCHITECTURE.md`, `docs/RELEASE.md`, changelog fragments, CI validators | The rest not started |

**Release state.** The last Stable is 0.8.1 (2026-12), a hotfix on 0.8.0: the lift-off and hover handling refit (#696) and an empty ERFS at spawn (#697). 0.8.0 (2026-12) carries HeliSim, the Phase 2 to 4 work, the `vtx` to `hct` rename, the CAS rework, the single helmet display and the Hydra rocket types. It requires HeliSim Core 1.6.1. The next Dev builds are 0.8.2.x unless `tools/devbuild.json` names another number.

**Branching.** One track: branches cut from Main, one small PR each, a changelog fragment on every PR that touches `addons/`. Docs and tooling may be pushed directly by an admin. The two-track arrangement of the 0.8 cycle ended when #632 merged.

---

## What the references teach

Both reference mods converge on the same architecture, arrived at independently:

1. **One hub addon owns the vehicle base class**; every other addon forward-declares it and delta-extends (`class vtx_H60_base;` … `class vtx_H60_base: Heli_Transport_01_base_F { <only my delta> }`). AH-64D: `fza_ah64_controls` → 30 leaf addons. MH-47G: `pgs_hooker_core` → `pgs_mh47g_block1` → `pgs_hatchet`.
2. **`config.cpp` is a manifest, never content** — CfgPatches + `#include`s, one `.hpp` per config root class.
3. **Data lives in config, code lives in SQF.** Flight-model geometry, performance tables, mass tables, damage thresholds are config classes read via `configOf _veh >> "..."` — so `diag_mergeConfigFile` can hot-reload tuning in a running game with zero rebuilds (MH-47G's stated reason for its entire PBO layout).
4. **All per-vehicle state is `setVariable` on the vehicle object**, prefix-namespaced (`fza_systems_*` / `PGS_sys_*`), initialized behind a `local _veh && !initialized-flag` guard, broadcast only on change (both mods have a change-only publisher helper).
5. **Systems run as one ordered pass** (electrical → APU → hydraulics → fuel → engines → consumers) with explicit locality tiers: owner-only integrators, every-client derivations, interface-only presentation.
6. **Displays are native `class MFD` + `setUserMFDValue/Text`**, with a single header owning the slot allocation and (AH-64D) a doc generator that *detects index collisions*.
7. **Conventions are machine-enforced** (AH-64D: `checkFilePaths.py` in CI + pre-commit, HEMTT lints, stringtable-usage lint) — not documented and hoped for.
8. **Version is generated, never hand-edited** (AH-64D: a HEMTT hook writes `version.hpp` with semver + git hash into every addon's CfgPatches).
9. **Comments carry rationale with dates** (MH-47G: every non-obvious line records *why*, *when*, and *what failed before* — failed experiments are kept as documented warnings, and project rules have names: "shadow-not-merge law", "locality law", "no setMass").

H-60 already has the right skeleton — Hatchet interaction framework modules, CBA/ACE macros available in `main`, mostly-correct delta-extension in the leaf addons — but violates 1, 2 (partially), 3, 4, 5, 7, 8 in places, and has accumulated significant debt. The plan below is ordered so that each phase makes the next one safer.

---

## Phase 0 — Correctness fixes (ship as its own small PR, before anything else)

> **STATUS: COMPLETE (2026-09-04).** Every Phase 0 item below plus the addendum's Phase 0-grade findings shipped across the fix-branch PRs and landed in **Stable 0.7.9** (Workshop + GitHub release v0.7.9). The dev-test loop that carried them (the `push_dev.py` devbuild pipeline, automated version stamping) is now standing infrastructure — see the Phase 3 note. Next: Phase 1.

Real bugs found in the audit, independent of any refactor:

| # | File | Bug | Fix |
|---|---|---|---|
| 0.1 | `addons/uh60_hoist/functions/fnc_raiseHook.sqf:4` | Raise remote-executes **`fnc_lowerHook`** on the owner | Point at `fnc_raiseHook` |
| 0.2 | `fnc_raiseHook.sqf:6`, `fnc_lowerHook.sqf:6` | `private _heli = vehicle player;` shadows the `params` argument → `objNull` when remote-exec'd on a dedicated server | Use the passed `_heli` |
| 0.3 | same files | Unthrottled `while {flag} do {}` busy loops inside `spawn` | Rewrite on CBA PFH (see Phase 5.4) — interim: add a sleep/yield |
| 0.4 | `addons/main/script_macros.hpp` | `HIDDENSELECTION_EM_GOARND…EM_VS` defines are **off by one** vs the `HIDDENSELECTIONS` array; `hs_esss` (index 28) has no define | Re-index; audit every use site for baked-in compensation before fixing |
| 0.5 | `addons/uh60_engine/functions/fnc_setup.sqf:16-17` | `ENG1_PWR` initialized twice, `ENG2_PWR` never | Initialize both |
| 0.6 | `fnc_setup.sqf:35` | `player addEventHandler ["SelectedRotorLibActionPerformed", …]` leaks a duplicate handler every module start; shutdown never removes it | Guard with a stored-EH-id check (MH-47G pattern: store id in a variable, add only if nil) |
| 0.7 | `fnc_setup.sqf:12-14` | Per-vehicle EH id / fuel / altitude stored in **mission globals** — two H-60s clobber each other and shutdown removes the wrong EH | Move to `setVariable` on the vehicle |
| 0.8 | `addons/uh60_flir/functions/fnc_autoScanPattern.sqf:16`, `addons/uh60_engine/functions/fnc_engineEH.sqf:10` | Unconditional `systemChat`/`diag_log` spam in hot paths | Delete or wrap in the debug setting |
| 0.9 | `addons/uh60_hoist/ACE_Actions.sqf:2-4` | Computes `localize LSTRING(RescueHoist)` then passes the hardcoded literal instead | Use the localized variable |
| 0.10 | `addons/uh60_hoist` | Hoist ACE actions defined **twice** (config `ACE_SelfActions` + `ACE_Actions.sqf`) | Keep one source (config) |
| 0.11 | `addons/uh60_weapons/functions/fnc_getLaserCode.sqf:10-13` | Guards only `_index == -1`, then indexes `vtx_uh60_weapons_laserCodes # _index` unchecked → **zero-divisor script error** when the MFD value is out of range (reported: issue **#436**, with RPT) | Clamp/validate `_index` against the array bounds; handle unmatched `_type` (currently leaves `_pylon` nil) |
| 0.12 | `addons/uh60_fd/Armakeybinds.hpp:49,74` | ALT-hold increase/decrease keybinds format **`KnobFD%1_BALT`** but the cockpit interaction classes are `KnobFD*_ALT` (`cfgHctCockpit.hpp:379-389`) — the interaction can never resolve (part of issue **#547**) | Fix the name; test *all* FD inc/dec binds — a second, framework-side fault exists (below) |

Framework-side note for 0.12: `Interaction-Framework/addons/interaction/fnc_knobAnimate.sqf` evaluates `hct_interaction_knobHolding # 0` via a **non-lazy `&&`** while the global may still be undefined (first keybind use before any mouse-knob interaction → script error, knob never moves), and carries an unconditional `diag_log` in the knob hot path. That fix belongs in the framework repo (`D:\Documents\GitHub Repos\Interaction-Framework` locally) — file it upstream alongside the `//Delete if framework ever gets updated` workaround already noted in `main/XEH_postInit.sqf`.

**Verify:** hoist raise/lower on a dedicated server with a non-owner operator; two H-60s spawned simultaneously running engine module; RPT clean of the spam lines.

---

## Phase 1 — Base-class consolidation (the corrected Snow plan)

> **STATUS: COMPLETE (Stable 0.7.10, 2026-10-06).** Single ownership (#603), the config-owner move (#607/#608/#609) and the tidy PR all merged; the config-dump harness proved every step byte-identical in values. #510 was the acceptance test and came back *partially* fixed: #617 restored cabin attenuation for the door-gun, window and cargo seats, while the copilot and troop-commander seats stay loud pending a model fix (View Geometry LOD, see the MH-47G note under §Reference update). Soak found no restructure regressions.
>
> **Detailed execution plan: `docs/phase-1/PHASE_1_PLAN.md`** (work packages, verification harness, do-NOT list). Amendments since this section was written: the HH60 separates into its own addon `addons/HH60` (the Air Force bird; ruled 2026-08-17/2026-08-29), `vtx_UH60M_MEDEVAC` moves to UH60 with the Army family (ruled 2026-08-29), and the PR-split question goes to the team at kickoff. Issues #510 and #439 sit on the Phase 1 milestone as acceptance tests.
>
> **End-state note (updated 2026-09-06, as-built):** the asset/config split (§Phase 2.5) was executed *inside* Phase 1 rather than after it. The 2026-09-05 load-order experiment removed its only prerequisite (rapified external inheritance is a by-name reference resolved at config read time — the "MFD-wiring inversion" was never needed), so after WP1 staged single ownership in UH60 (#603), the consolidated declarations moved straight to `uh60_config` (PRs #607/#608/#609) and `UH60` went asset-only. §Phase 2.5 holds the as-built record. The MEDEVAC-to-UH60 amendment in the note above is superseded — it lives in `uh60_config/config/vehicles/` with its siblings.

The Snow game plan's direction is right (make `addons/UH60` the sole owner of `vtx_H60_base`; convert the other three declaration sites to deltas/stubs; fix duplicate variant deltas; fix `requiredAddons`). Apply it **with these corrections**, all verified against the tree:

1. **`vtx_HH60` has the same duplicate-delta bug** the plan fixes for `vtx_UH60M`/`vtx_UH60M_SLICK` — declared in `UH60/config/cfgVehicles.hpp:498` *and* `uh60_config/config/cfgVehicles.hpp:340`. Merge it the same way. (The plan wrongly says UH60 doesn't declare it.)
2. **The H60_SFX bullet is half-fictional.** Its `vtx_H60_base` block (config.cpp:200-312) contains *only* sound properties (`soundEngineOn*`, `class sounds`, `class soundsext`). The "turret attenuation deltas" mostly don't exist; the one real property (`playerPosition = 1`, line 197) sits on the **vanilla** `Heli_Transport_01_base_F → CargoTurret` and must not be moved into `vtx_H60_base`. Note: H60_SFX also redeclares **76** `vtx_*` classes total (audit) — the sound-delta cleanup should sweep Compat.hpp's siblings too.
3. **uh60_config cannot become a bare forward-declare stub.** Its `vtx_H60_base` body also carries `#include "CfgTextureSources.hpp"` (a per-vehicle `class TextureSources`), `#include "hct_minigun.hpp"` (full `hct_turret_1` interaction tree), and `class hct_turret_3` — none of which the Snow plan inventories. Either move all of it to UH60, or (simpler, and the reference-blessed pattern) **leave uh60_config as a genuine delta-extension** containing exactly this content. Delta-extension from a later-loading addon is the normal pattern in both reference mods — the goal is *one full declaration + N deltas*, not *one declaration + zero deltas*.
4. **`GVAR(lockSeats)` must not be copied verbatim.** `PREFIX vtx` + `COMPONENT ace_viv` → it expands to `vtx_ace_viv_lockSeats`; pasted into a UH60-owned file it would expand differently and silently break ace_viv's scripts. Keep `ace_viv` as the one-property delta it already is.
5. **Collision precedence: prefer the later-loading addon's value, not UH60's.** `uh60_config` and `H60_SFX` declare `requiredAddons` on `vtx_UH60`, so today's load order is deterministic and *their* values win. Keeping UH60's value on a collision would change live behavior.
6. Add **`vtx_S70i`** (renamed from `vtx_S70M` 2026-09-07, declared only in uh60_config) to the spawn-test matrix; the plan omits it entirely.
7. Line numbers in the plan have drifted (`vtx_UH60M` is at UH60:460, SLICK at :552; uh60_config deltas at :63/:277) — navigate by class name.
8. The `requiredAddons` fixes stand: add `"vtx_UH60"` to `MH60M/config.cpp:9` and `MH60S/config.cpp:9`.
9. `MASS_*` macros live in `uh60_config/script_component.hpp:20-42`; `ANIM_INIT` is already shared in `main/script_macros.hpp:10`. If the animation-source file moves, move the MASS defines to a shared header; `hct_minigun.hpp` additionally depends on `POS_MOVE_CABIN_COCKPIT` — find its home before relocating.

**Verify:** the Snow plan's §6 procedure, with the value-capturing config diff below instead of its broken snippet (its `fullText (_x select 0)` grabs child entries, and names-only diffing misses silent value changes):

```sqf
private _cfg = configFile >> "CfgVehicles" >> "vtx_UH60M";
diag_log str (configProperties [_cfg, "true", true] apply {
    [configName _x,
     if (isNumber _x) then {getNumber _x}
     else {if (isText _x) then {getText _x} else {getArray _x}}]
});
```

---

## Phase 2 — Delete first, refactor second

Cheap, zero-behavior-change, and a prerequisite for HEMTT (Phase 3). Delivered as a chain of small sequential PRs per the standing policy (ruled 2026-10-07), each reviewed as pure deletions/renames, and built on the HeliSim integration branch for the 0.8 cycle rather than on Main.

> **STATUS: COMPLETE (2026-10-09).** All four PRs merged into `UH60-HeliSim-Integration` and reached Main with #632. One deferred item is still open: `mfdDefines.hpp` exists in two copies (`h60_mfd`, `h60_weapons`), and reconciling them is the first step of the Phase 5.5 slot ledger. The note below is the as-written record from 2026-10-08.
>
> **Four PRs against `UH60-HeliSim-Integration`:** #637 (11 include-case fixes + the GAU-21 duplicate header), #638 (37 dead files), #639 (~440 lines of commented-out code, two all-comment files, the stale View-Gunner-LOD comments), #640 (three byte-identical livery textures folded, plus a livery bug fix found during the check). Every one proven by rebuilding the affected addons and comparing the rapified `config.bin` before and after. **As-built record, re-audit numbers, deferred items and the verification method: `docs/phase-2/PHASE_2_PLAN.md`.** Corrections to the list below from the re-audit: 2.1 is 11 paths, not 12 (the `uh60_sfmplus` one died with HeliSim); every `uh60_fd` / `uh60_sfmplus` item is moot (addons deleted by #632); the `uiDefines` and `flir/bones` duplicates were already fixed by Phase 1's tidy PR; the **`mfdDefines` reconcile is deferred** while Brad edits the `uh60_mfd` copy for HeliSim's cockpit slots; the `condition = "0"` blocks are live config, not comments, and wait for a decision plus the in-game harness.

**2.1 Fix the 12 case-broken `#include` paths** (audit §3.5: `main/config.cpp`, `MH60S`, `stretcher`, `UH60` ×3, `uh60_anvishud`, `uh60_config`, `uh60_fms` ×2, `uh60_sfmplus`). Windows tolerates them; HEMTT/Linux CI will not.

**2.2 Delete dead files:**
- 7 empty (2-byte) files — 3 are PREP'd: `uh60_doorguns/fnc_setKeybindText.sqf`, `uh60_fd/fnc_movePitchBank.sqf`, `uh60_weapons/fnc_toggleLaser.sqf` (remove the PREPs too)
- 7 orphan never-PREP'd SQF incl. `uh60_fms/fnc_calculatePerformance.sqf` (which defines misspelled `vtx_uh60_fmplus_fnc_*` globals — its logic returns in Phase 5.3 as config tables), 3 stale `ccfs` duplicates in `uh60_mfd`
- ~30 orphan `.hpp`: 16 in `uh60_mfd/config` (the abandoned flat→nested MFD refactor — finish it: keep nested, delete flat), all 9 of `UH60/config/MFD/` except `MFDConfig.hpp`, `MH60M/config/cfgFunctions.hpp`, `MH60S/config/gau21L.hpp` (byte-dup of `gau21L_free.hpp`), missing-file includers `UH60/config/turrets/doorguns.hpp`, `uh60_mfd/.../tac_draw.hpp`
- `.travis.yml` (dead, references scripts that don't exist), `tools/.vscode/tasks.py` (JSON misnamed `.py`)
- `uh60_sfmplus`: dead `fn_antiLift.sqf`, `fn_eventGetIn.sqf`, the commented-out half of `cfgFunctions.hpp`

**2.3 Deduplicate:**
- `mfdDefines.hpp` ×3 (`UH60/config/defines/`, `uh60_mfd/config/`, `uh60_weapons/config/` — 108 diverging lines between the latter two). Reconcile into **one** header; this becomes the seed of the MFD slot ledger in Phase 5.5.
- `uiDefines.hpp` byte-dup across `uh60_ui`/`uh60_doorguns` (ui currently includes the *doorguns* copy) → one copy, one owner.
- `flir/bones.hpp` == `flir_bones.hpp` in uh60_mfd.
- Optional space win, defer if noisy: 11 identical `env_land_co.paa` under `UH60/Data/*`, `NM_nohq.paa` == `NM_smdi.paa` in uh60_weapons (a normal map shipped as specular — check which is *intended*).

**2.4 Trim the comment graveyard where it's noise** (1,622 commented-out lines; 11 `condition = "0"` blocks; the four copy-pasted `#undef PREP` comment blocks). Exception per the MH-47G convention: keep commented code that documents a *failed experiment*, and label it as such.

**Verify:** full build + the Phase 1 config-dump diff (should be byte-identical), plus in-game MFD page walk (the flat→nested completion is the only risky deletion).

---

## Phase 2.5 — Asset/config split: uh60_config becomes the config owner (ruled 2026-09-05 · **EXECUTED inside Phase 1, 2026-09-05/06**)

**Riverman + BroBeans (internal decision, surfaced and recorded 2026-09-05):** the long-term architecture is the AH-64D's shape — **one config-owner addon + asset-only model PBOs**. `uh60_config` is the sole owner of the fleet's vehicle-class config; `UH60` is a pure asset PBO (p3d + model.cfg, textures/rvmats, sounds, crew anims, fonts, stub CfgPatches). The folder keeps the `config` name for sister-team parity and ships as `hct_h60_config` under the PBO-prefix adoption. Prime motivator (BroBeans): config iteration stops repacking the ~700-binary model PBO — small diffs, small Workshop hotswaps.

**As-built record.** The section as originally written gated the move behind an "MFD-wiring inversion" (uh60_config loaded last, so it supposedly could not own declarations that the screen addons' templates derive from). BroBeans challenged the gate; a controlled load-order experiment (2026-09-05, WP0 harness, scratch branch, never published) settled it: **rapified `class X: Y` external inheritance is a by-name reference resolved when the config is read, not when the addon loads** — a template addon may load *after* the deriving addon with byte-identical values, zero RPT errors, and only inert `classOrder` shifts. The inversion was never needed; the vehicles keep mounting the screen templates via externs, and the screen addons declare edges on `vtx_UH60_config` instead. (Build-time rapify remains strict per translation unit — parents must be forward-declarable in-unit — which shapes the scaffolding, not the architecture.)

Executed as Phase 1 PRs, each proven with the config-dump harness:

1. **PR A — #607** (`restructure/config-owner-variants`): edge flip (uh60_config's screen edges dropped; every re-opener gains `vtx_UH60_config`) + the Army family and S70M merged into sole declarations under `uh60_config/config/vehicles/` (one .hpp per vehicle — BroBeans' layout). Proof: 0 value changes, 65 inert classOrder shifts.
2. **PR B — #608** (`restructure/hh60-addon`): `vtx_HH60` merged into its own addon (`addons/HH60`, CfgPatches `vtx_hh60` — renamed from `vtx_HH60_addon` on BroBeans' review to match house style; the plan's "distinct from the vehicle class" caution was unfounded, per the long-standing `vtx_mh60m`/`vtx_MH60M` precedent) — otherwise the Phase 1 WP3 plan, unchanged.
3. **PR C — #609** (`restructure/uh60-asset-only`): `vtx_H60_base` + the entire UH60 config tree (~40 files: turrets, cfgVehiclesParts, MFD screens, weapons/magazines/sounds, crew, CfgMoves, fonts declaration, editor subcategory) moved to uh60_config, the old base delta folded back into single declarations; UH60 reduced to the asset stub (keeps its CBA version check, XEH boilerplate, stringtable, Font assets).
4. **PR D** (`restructure/phase1-tidy`): dead-file deletion (orphaned MFD/base screens, doorguns.hpp), dependency audit (uh60_doorguns gains the config edge for `vtx_wpn_m134`), CfgAnimationSourcesInherit documented as the MH60M/MH60S rapify scaffold it is, this docs catch-up.

**MH60M/MH60S keep their own vehicle declarations** (ruled 2026-09-05: they stay as they are) — deltas deriving from the owner's base, the same shape as before. Their step-4 relocation from the original sequencing is dropped.

**Verify:** the Phase 1 config-dump harness per PR (byte-identical values; classOrder-only shifts as declarations change contribution slots), spawn matrix, and a full MP smoke on the merged result — load order was the entire predicted risk surface, and the experiment showed it isn't one.

---

## HeliSim — the flight model arrived early (0.8 cycle, 2026-10)

> **STATUS (2026-12-12): ON MAIN.** #632 merged on 2026-10-09. The pack has followed Core since: FMC sub-modes (#666), and Core **1.6.0.0** (#672), which moved ground contact and the wheels into Core (rigid body, Core wheels, Arma's wheels removed) and deleted the pack's own taxi scripts. The Core version that ships with Stable 0.8.0 is pinned in the release PR. Two points below are superseded:
> - **No pack-side reader.** Core's published `bmkhs_*` variables are its interface, listed in Core's `docs/AIRCRAFT_GUIDE.md`. The pack reads them directly, with no default, and CI checks every name against `tools/core_names.txt` (rule 6 in `docs/ARCHITECTURE.md`).
> - **Slot numbers.** HeliSim's cockpit slots are now 100 to 108 and `mfdMaxUserValues` is 109. Re-measure before the 5.5 ledger is written.
>
> The text below is the 2026-10-08 record.

Not in the original plan. BradMick's **HeliSim Core** (`bmkhs_helisim`, Workshop 3806917476; airframe-agnostic blade-element rotor + fuselage/wing aero + engine, drivetrain, declarative electrical/fuel systems graph, flight director, repair; APL-ND licensed, consumed as a dependency like CBA, never forked) shipped in September, and Brad delivered the H-60 companion pack as **PR #632** on 2026-10-06. It is the first iteration of a brand-new flight model and will iterate for a while before it merges, so it is treated as the trunk of the 0.8 cycle rather than a feature PR.

**What #632 does to the tree:** deletes `uh60_engine`, `uh60_fd` and `uh60_sfmplus` outright; adds `uh60_helisim` (the airframe declaration — airfoils, components, controls, engine, flight controls, fuel, fuselage, hitpoints, mass, rotor, wings — plus the Hatchet glue: `cockpitAllowed` / `cockpitInteract` / `cockpitBind`, the FD knobs, FMC input, cockpit display updates) and `uh60_ground` (the #621 taxi / parking-brake / wheel-brake logic relocated out of `uh60_engine`); `BMKHS_FM_OVERRIDE` zeroes the vanilla rotorlib coefficients and `RotorLibHelicopterProperties` is gone, so **the Advanced Flight Model no longer exists for the H-60** — HeliSim *is* the flight model, not a toggle; vendors Core's headers under `include/bmkhs_helisim/`; moves ~50 cockpit CBA keybinds to `CfgUserActions`; and claims MFD slots 50–52 and 98–106 (`mfdMaxUserValues` is now 107). Cockpit switches follow one rule, documented in `docs/HATCHET.md`: Hatchet is the only thing that moves a control, HeliSim is the only state, the pack never animates a HeliSim control. Open HeliSim-side items are tracked in `docs/HELISIM_TODO.md`, not here.

**Dev-test state:** 0.8.0.1 (HeliSim alone) and **0.8.0.2** (2026-10-08: + hoist operator #630, MLASS retirement #631, door-gun arcs #633) are on the Workshop Dev branch; test card published. Core **1.2.1** (2026-10-07) added the **idle gate** we asked for after 0.8.0.2's predecessor ran every H-60 on the map every frame (13 cold aircraft ≈ 8 fps): an aircraft is only simulated while a player is aboard, an engine or the APU is on, the rotor turns, or the battery bus is on. Consequences to know: AI-only crews do not wake the simulation (Brad's AI pilot is a later Core item), and a dedicated server simulates every running aircraft nobody owns.

**What it supersedes in this plan:**
- **5.1 (engine/electrical generation, ordered systems pass)** — Core owns the pass now (producer → converter → storage → circuit → consumer graph, per-engine state machine, interlocks, publish-on-change `bmkhs_*` vehicle variables). The H-60 keeps only *consumers*: displays, sounds, cautions reading Core's published state. The two-generation cutover, the switch-scrape tier and the publisher closures are no longer ours to build.
- **4.5 (sfmplus boundary)** — struck; the addon is gone. The accessor-layer idea survives in a smaller form: read Core's `bmkhs_*` variables through one pack-side reader so Core's naming can change without touching every consumer.
- **4.1 / 4.2** — the `uh60_sfmplus` conversion and the two wrong-prefix settings in `uh60_engine`/`uh60_fd` went with their addons (`uh60_ground` re-registers SimpleStartup correctly). `H60_SFX` still needs its registration cleanup.
- **5.3 (performance/mass tables)** — mass is Core's `Equipment` block and the FMS performance page now reads Core; the `fnc_calculatePerformance` rebuild is off the list. The TM-sourced cruise/hover tables may still be wanted as a cross-check of what Core produces.
- **5.7 instant start** — the quickstart now drives the Hatchet interactions, so it fast-forwards the real state machine (the MH-47G design) rather than bypassing it.
- **Issue #498 (AFM ground desync)** — the RotorLib brake path the root-cause hypothesis described no longer exists; re-verify ground behaviour on a dedicated server under HeliSim + `uh60_ground` before closing.
- **Phase 3's `uh60_sfmplus` and `uh60_fd` mentions** are moot.

**What it changes for the rest of the plan:**
- **5.5 slot ledger:** HeliSim's claims (50–52, 98–106) are real now; the CAAS region moves to **107–255**. The reconciled `mfdDefines` still becomes the ledger, after Brad's slot edits settle.
- **4.x keybind convention:** HeliSim chose `CfgUserActions` for cockpit controls while the rest of the mod uses CBA keybinds. Decide the house rule before Phase 4's keybind consolidation.
- **5.2 WCA registry** gains its data source: Core publishes bus, generator, engine and fuel state; the FIRE and BATT LOW lamps wait on Core features (`HELISIM_TODO.md`).
- **Ground handling** is now a Core-vs-pack question (`uh60_ground` sets velocity directly; see the TODO).
- **MP locality of the cockpit:** the owner runs the solve; the copilot's switches cross the network via a CBA event and displays are written only where the aircraft is local. Unverified on a dedicated server as of 0.8.0.2 — it is the big unknown on the test card.
- **Risks on record:** hard dependency on Core ≥ 1.2.0 (testers must track two Workshop items plus the Interaction Framework dev branch); no flight-model choice for users; yaw authority is being chased in Core (the tail rotor currently needs several times real thrust); the Phase 2.3 `mfdDefines` reconcile and anything in the 24 addons #632 edits must be done on its branch.

---

## Phase 3 — Build system: HEMTT migration + real CI

> **STATUS: COMPLETE.** Delivered in two parts. #651 to #662 (2026-10-09 to 2026-10-11): the HEMTT project, the tree made to parse under it, the Linux CI job, the build-for-build equivalence proof, `push_dev.py` and the Stable path on HEMTT, and the tree validator in CI. #667 and #668 (2026-11-14, 2026-12-10): changelog fragments, the folder renames, SCons retired, and `hemtt check --pedantic` at zero warnings. Since Phase 4, CI fails on any new warning. How the pack is built and released now: `docs/RELEASE.md`.
>
> **Naming, as it ended up.** The paragraph at the end of this section treated the class-side `vtx` to `hct` rename as a distant, breaking aspiration and the names as frozen. That was overturned on 2026-11-15: #668 renamed every identifier to `hct_*` in one step, and the break was accepted as a one-time cost announced in the 0.8.0 notes (2026-11-18). `h60_compat_vtx` keeps the old CfgPatches names, the old vehicle classnames and the old function names loading; it does not cover every old weapon and magazine name, nor saved CBA settings, and that was ruled acceptable. Names are frozen again from 0.8.0 (rule 4 in `docs/ARCHITECTURE.md`). `$PBOPREFIX$` paths were never renamed.
>
> **Detailed plan:** `docs/phase-3/PHASE_3_PLAN.md` (2026-10-09) — work packages WP0–WP5, the PBO-naming table, and the open rulings. The items below are the original scope; the phase plan is authoritative where they differ (notably: 3.1 is already satisfied by HEMTT reading `script_version.hpp` natively, only one live `__EVAL` site exists, in `H60_SFX`; and PBO naming was **ruled 2026-10-09**: project prefix `hct` plus lower-case `h60_*` folder renames, no rename hook — the "folder renames deferred" note below is superseded, see the phase plan §6).

Model directly on AH-64D (the only reference with visible build infra). An abandoned attempt already exists (`origin/hemtt-gh-action`, `.gitignore` entries) — restart it now that 2.1 unblocks it.

**Standing infrastructure from the 0.7.9 cycle (2026-08/09, PRs #585/#587/#600):** a devbuild pipeline now exists — `push_dev.py` builds and uploads Workshop Dev builds from a branch with squashed PR merges, queued (not cancelled) concurrent rebuilds, and automatic dev version stamping. That partially delivers 3.1's "version is generated, never hand-edited" for dev builds; the HEMTT migration must absorb this pipeline (same behaviors on `hemtt` instead of SCons), not sidestep it. Stable-build gotcha recorded during the 0.7.9 ship: a stable build produced via the dev pipeline must swap in the repo-root Stable `mod.cpp` (the pipeline stamps the Dev-branded one). **Added 2026-10-08 (#635/#636):** the devbuild bot now resolves a changelog-only conflict by taking the PR's copy, so a stacked PR no longer gets skipped merely because its parent's squash already inserted the shared changelog lines; and `tools/build.json` may name the next Stable in `devNextVersion` ("0.8.0.2" = next Stable 0.8.0, lowest build 2) for a minor/major cycle the patch-plus-one rule cannot derive — honored only while it is ahead of Main's version, so it retires itself at the release. Two traps for the HEMTT port to design out: `push_dev.py` checks out the *local* `devbuild` branch without fetching (it has built a stale commit twice), and two back-to-back merges to Main queue two regenerations that each run the workflow file as of their own trigger commit, so the older one can finish last and overwrite the newer stamp.

**3.1 HEMTT project** — `.hemtt/project.toml` with `prefix = "vtx"`, `mainprefix = "z"`, `[version]` as the **single source of truth** (currently version lives in 4 places disagreeing: `script_version.hpp` 0.7.7.4, README badge 0.7.6.0, changelogs, git tags v0.7.8). Port AH-64D's `pre_build/version_files.rhai` hook: generate `version.hpp` (semver + git hash + addon manifest) into every addon, gitignore it, `#include` it in every CfgPatches — retiring the hand-maintained `BUILDHASH`/`RELEASENAME` lines nothing consumes.

**3.2 `hemtt launch` profiles** (`.hemtt/launch.toml`): `minimal` = CBA + ACE + Hatchet Framework workshop IDs; `profiling` extends it with Arma Script Profiler. This replaces tribal knowledge about test setups.

**3.3 Expect `addon.toml` escapes**: MFD-heavy addons using `__EVAL` (uh60_mfd, uh60_anvishud, uh60_fms) will likely need `[rapify] enabled = false` exactly as AH-64D's mpd addon does. If any addon needs binarization HEMTT can't do, wrap with a thin SCons/script orchestrator as AH-64D does — but note the current build *binarizes nothing anyway* (the `print.exe` hack), so plain `hemtt build` loses nothing.

**3.4 CI (`ubuntu-latest`, finally possible):**
- `hemtt check --pedantic` on every push
- Port AH-64D's `tools/checkFilePaths.py` with vtx-appropriate regexes (addon names, `fnc_*.sqf`, config `.hpp` naming) + add: include-path case validation, PREP↔file parity, empty-file detection, BOM check. Wire as pre-commit too.
- Un-kill the `validate` job in `build.yml` (currently fully commented out, referencing 3 validator scripts that don't exist — `tools/` has only `sqf_validator.py`).
- Keep the Windows job only if binarization returns; release via `hemtt release` (signed, archived).

**3.5 Repo hygiene:** one changelog (merge `CHANGELOG-DEV.md` into `CHANGELOG.md`, keep the sectioned format), fix release-drafter's 3-part tag template and placeholder text, rename the two issue templates with trailing spaces in their filenames, fill `AUTHORS.txt`/`meta.cpp`/`author=""` fields, delete stale branches (8 branches >12 months).

**PBO naming (direction set 2026-08-18, final call at Phase 3 execution):** released PBO filenames are `hct_h60_*` (SCons-era), classes are `vtx_*`, folders are a third scheme. **Riverman's ruling: the `hct` brand stays in filenames** — `hct` (Hatchet) is the team's *current* prefix; `vtx` is the legacy "Vortex" project name (pre-Hatchet, before Yannik chose the name) and should not be promoted into new naming. Direction: **`hct_h60_<component>` with the redundant `uh60_` stripped at build time** (`hct_h60_engine.pbo`, `hct_h60_mfd.pbo`), implemented in the HEMTT migration (folder-name→output mapping or pbo name overrides), announced in the changelog at the next minor bump so server mod-whitelists change once. Accepted cost: filename ≠ CfgPatches class (`vtx_uh60_engine`) — tolerable, and the class-side `vtx`→`hct` migration is a **known long-term aspiration but a breaking change** (missions' `addons[]`, function names, CBA settings, keybinds) that must not ride along casually; if ever attempted it needs a deprecation-alias strategy (Phase 4+ at the earliest, own decision). Layer rules regardless: `$PBOPREFIX$` (`z\vtx\addons\...`) is frozen — paths are baked into configs and p3ds; folder-case renames (`UH60` → `uh60`) deferred until a model-touching release.

---

## Phase 4 — Convention unification

> **STATUS (2026-12-12): structural work complete.** One optional item is open. Detailed plan, rulings and proofs: `docs/phase-4/PHASE_4_PLAN.md` and `docs/phase-4/proof/`.

The audit found three function-registration styles, four CBA-settings idioms, hardcoded names throughout, and dependencies nobody declared. Most of the fix arrived early, inside the H-60 overhaul (#668). Phase 4 proper closed what was left.

| Item | State | Delivered by |
|---|---|---|
| 4.1 One function style | **Done.** CBA `PREP` everywhere. `h60_helisim` is the one deliberate exception: it follows HeliSim Core's pack template so a HeliSim author can read it like any other pack | #668 |
| 4.2 One settings idiom | **Done.** `initSettings.inc.sqf` files on `CBA_fnc_addSetting`. Setting names did not change | #668, #673 |
| 4.3 Macro discipline | **Standing rule, not a rewrite.** A file converts to `GVAR`/`FUNC`/`LSTRING` when it is next touched. No mass rewrite | Ruled |
| 4.4 Truthful `requiredAddons` | **Done** | #668 |
| 4.4 The base depending on its leaves | **Done.** The cockpit moved out of the base into one new addon, `h60_hatchet`, which holds every Hatchet interaction point and calls the systems' functions by name. `h60_config` now names no function outside itself and `h60_main`; the `base-layering` check in CI holds that. This is the AH-64D's `fza_ah64_hatchet` shape, chosen over the original "each system adds its own switches" design so the layout is one its authors already know. Proved identical to Main by the in-game config dump | #675 |
| 4.5 Core boundary | **Closed without a reader.** Core's published variables are its interface. The pack reads them directly by Core's rule (no default). The `core-names` check in CI fails on a name Core does not publish, so a Core rename shows up on the PR that updates the vendored headers. Older reads that still carry a default convert when their file is touched | Core name check, #674 |
| 4.6 Localization | **English coverage done.** Translations are community contributions | #668, #673 |
| 4.7 Keybind convention | **Ruled: every pack keybind lives in the engine's controls menu** (`CfgUserActions`). No CBA keybinds remain | #668, #673 |
| Branding (`vtx` to `hct`) | **Done** by the ruling of 2026-11-15. See the naming note under Phase 3 | #668 |
| Zero HEMTT warnings | **Held by CI.** A new warning fails the build | #668, Phase 4 CI rule |
| `remoteExec` to CBA events | **Open, optional.** 27 sites in six addons (`h60_hoist` 12, `h60_mfd` 5, `h60_flir` 3, `h60_fms` 3, `h60_misc` 3, `h60_cas` 1). Servers with a strict remoteExec whitelist break the hoist, FLIR, FMS and MFD until this lands. It is the one item that changes behaviour, so it needs its own multiplayer tester wave; timing is undecided | — |

**Lesson recorded for later phases.** The offline config compare cannot prove load order or a changed parent class. The first build of #675 compared clean offline and still lost an ACE attribute and reordered two lists in game. Any change that adds a `requiredAddons` edge or re-opens a base class from another addon needs the in-game dump compared against Main (`docs/phase-4/proof/wp4-inversion.md`).

**What Phase 4 hands to Phase 5.**
- One place for cockpit switches. A new panel adds its interaction points in `h60_hatchet/components/` and its logic in the owning system addon.
- A CI check that names every Core variable the pack depends on.
- A build that fails on the first new warning.

The original 2026-10 item text (4.1 to 4.7) is in this file's git history and is summarised, with measurements, in section 3 of the phase plan.

---

## Phase 5 — Systems architecture upgrades

> **STATUS (2026-12-12): planning.** No detailed plan exists yet; it will live at `docs/phase-5/PHASE_5_PLAN.md`. The items below keep their original text and names. What changed underneath them: Core owns the systems pass and ground handling; cockpit switches live in `h60_hatchet`; HeliSim's MFD slots are 100 to 108; the MLASS variant is retired and gets no new work; the pack-side Core reader in 5.1 is struck (see Phase 4, item 4.5). Not yet decided: which system goes first, and who takes which.

The payoff phase — where the reference patterns change what the mod *is*. Each item is independently landable.

**5.1 ~~One engine/electrical generation, one ordered pass~~ — SUPERSEDED BY HELISIM CORE (2026-10).** `uh60_engine` is deleted; Core runs the ordered pass (environment → state → input/FMC → fuel → mass → engines → transmission → rotor → systems → flight model → repair) on the aircraft's owner, with its declarative electrical/fuel graph, per-engine state machine and change-only published `bmkhs_*` variables — every bullet below is now Core's design, kept for the record of what we wanted and got. What remains on the H-60 side is the *consumer* work: sounds (H60_SFX plays on Core's `engState` changes), cautions (5.2) and displays (5.5) reading Core's state, plus the pack-side reader from 4.5. Original text:
- **Single switch-scrape tier** — all `animationSourcePhase` reads in one block; everything downstream consumes derived `GVAR(sys_*)` states. (The "AH-64 rule": a click can never wedge the machine; killing a prerequisite mid-start aborts the start with zero extra code, because interlocks are re-checked every pass.)
- **Per-engine state machine** (`OFF → MOTOR → START → RUN_GND ⇄ RUN_FLT`, abort paths hint the cause once, locally).
- **Locality tiers** declared per function: owner-only integrators (gated `CBA setting && player-in-crew && local`), every-client derivations, `hasInterface`-only presentation. Untagged state (`ENG1_PWR`, `BATT1_ENABLED`, `ESIS_COUNTER`, `MAP_Zoom`…) becomes `GVAR(...)`-tagged vehicle variables in the same sweep (Phase 4.3 rule).
- **Publisher closures**: adopt MH-47G's `_pub` (write-on-change broadcast) and `_pubDb` (deadband broadcast for continuous values) plus the `animateSource` deadband for gauge needles. Add a `vtx` equivalent of AH-64D's `fn_updateNetworkGlobal` in a common addon.

**5.2 Upgrade uh60_cas into a WCA registry.** Replace bespoke caution plumbing with the data-table pattern: one flat `[severity, text, condition]` array evaluated in the systems pass, feeding MFD text slots; master-caution edge detection with re-light on new entries; a power-up suppression window. Every entry anchored to a real hitpoint or derived system state — no faked sensors.
- **FLIR/PiP-disabled advisory (added 2026-08-20).** A Dev Branch tester reported the FLIR page "showing the TAC map" after deploy; root cause was PiP disabled in his Video options — the r2t feed was blank and the TAC map texture left on `MAP_SELECTION` by `fnc_switchPage`'s FLIR branch showed through. The mod never checks `isPiPEnabled`. Rather than a one-off `setUserMFDText` banner, register it in the WCA table as a proper advisory with TM 1-1520-280-10 caution/advisory vocabulary (e.g. the FLIR-failure / sensor-inoperative wording the -10 uses — confirm text against the TM digest before adopting), conditioned on `!isPiPEnabled` while a FLIR page is open, and suppress the PiP camera start in that state. Cheap prerequisite that can land any time before this: clear the `MAP_SELECTION` texture/material in the FLIR branch of `fnc_switchPage` so a blank feed reads as a dead screen, not a stale map.

**5.3 Performance/mass data → config — largely superseded (2026-10).** Mass is HeliSim's `Equipment` block in `helisim_mass.hpp` (per-variant seat and kit masses) and the FMS performance page reads Core's outputs; `fnc_calculatePerformance` was deleted by #632. Still open: the TM-sourced hover/cruise tables as a *cross-check* of Core's numbers, and the parts-mass table if cabin-config mass is wanted beyond what Core models. Original text: Rebuild the deleted `fnc_calculatePerformance` as a `class vtx_Performance` config table (hover-torque + cruise tables, limits) + a `linearInterp` reader — the exact MH-47G pattern (which itself ported the interpolator *from this mod's sfmplus*, so the code exists in-tree). Same treatment for a parts-mass table if cabin-config mass simulation is wanted. Design rule to adopt verbatim: **weight affects systems only — nothing may touch setMass/addForce** outside the flight model.

**5.4 Hoist rewrite — half shipped.** The *who may hoist* half landed: #627 (0.7.10) restricted control to the pilots and the pendant seat, and #630 (0.8 cycle) added the **hoist operator role** — the right crew chief enters/exits the pendant seat by ACE self-interaction and the role, not the seat, grants control; seat swaps use the native `MoveToTurret` (eject-and-reboard breaks animation-gated FFV seats, a law learned the hard way). Still open, the motion half: replace the CfgUserActions-global-flag busy loops with CBA-scheduled motion (PFH or the MH-47G self-rechaining `waitAndExecute` pattern, which they chose specifically because PFH timing stuttered against `animPeriod`), CBA keybinds instead of raw user actions, correct locality (Phase 0 fixed the acute bugs; this is the structural fix). Put `vtx_hook*` classes in `units[]`.

**5.5 MFD infrastructure.**
- **One slot ledger**: the reconciled `mfdDefines.hpp` (Phase 2.3) becomes the single header owning every `setUserMFDValue/Text` index, AH-64D-style (`MFD_OFFSET` blocks per screen). Convert the 31 raw-integer call sites to macros.
- **Port AH-64D's collision-detecting MFD doc generator** (`tools/mfd_documentation/document.py`) — it turns the ledger into docs *and* fails CI on index collisions.
- Page pattern: adopt the `fn_page<X>Draw` + `fn_page<X>HandleControl` pairing with a per-page persistent state hashmap (AH-64D `fza_mpd_mpdState`) where pages currently improvise.
- Gate displays on the electrical sim (`GVAR(sys_acBus)`) so avionics are consumers of 5.1, not independent.
- Decide the CCFS Pong clone's fate (it's 19 functions inside uh60_mfd): keep as an easter egg behind its flag or extract/delete — either way stop shipping its 3 stale duplicate files (done in Phase 2).
- **FMS input model (decided 2026-09-04, Riverman).** Cockpit interaction points cover only the FMS's **fixed function keys** (page/function row, CLR/ENT/arrows) — not per-letter/number buttons, which would be painful to click. Alphanumeric entry instead uses a **typed keyboard scratchpad** on the AH-64D pattern: their `fza_ah64_ku` addon installs a `CBA_fnc_addDisplayHandler ["KeyDown", …]` only while entry is active, swallows handled keys by returning `true`, maps DIK codes via `BIS_fnc_keyCode`, keeps the buffer/state as per-vehicle `setVariable`s, commits on Enter and cancels on Esc, and exposes a prompt API with per-type input **checkers** (free text / integer / grid / code) that pages use to request input. Port the shape, not the code verbatim (their numpad char map has a copy-paste bug mapping every digit to `DIK_NUMPAD0`). Ride with the Phase 5 FMS/waypoint work (#371); PR #591's function-row interaction points are the cockpit-side foundation. The MH-47G's CAAS MFD suite comes over to the MH-60M variants after the H-47 mod releases; the other variants keep the legacy MFDs (two cockpit generations coexist). Slot architecture settled: `userMFDvalue` capacity is per vehicle class (no pack split needed); Arma 2.20 raised the engine cap to 256 via `mfdMaxUserValues` (we currently set 100 in one place, `uh60_anvishud`, and use slots 0–97). Raise to 256; legacy/common writers keep 0–97 untouched on all variants; **CAAS gets the clean region ~~100–255~~ 107–255** (revised 2026-10: HeliSim claimed 50–52 and 98–106 and set `mfdMaxUserValues = 107`), shipped as a separate `uh60_caas` addon consumed by the MH-60M configs. The 5.5 slot ledger covers both regions. Diligence when this lands: in-game sanity test of a slot ≥100 at `mfdMaxUserValues=256`, confirm no per-frame cost. Secondary option verified in the AH-64D reference (`fza_ah64_missionplanner`): CT_WEBBROWSER popup displays for interactive panels (FMS/CDU, TAC map) — popup-only (cannot project onto cockpit glass), no slot limits, HTML reviewed like SQF.

**5.6 MH-60S (Knighthawk) rehabilitation.** The MH-60S variants are currently hidden from players — they broke after the 0.6.0 Army-model rework and are awaiting a dedicated pass. Their configs (including legitimate FLIR fits) are still in the tree and load-bearing for the class hierarchy, so the restructure phases must carry them along; schedule the actual rehabilitation after Phase 1 (deterministic base class) and 5.1 (systems consolidation), since both change the ground the Knighthawks stand on. Concrete inputs secured 2026-08-23:

- **TCG Navy asset intake (permission granted by the authors, Myth & Houdini).** Their Workshop reskin carries five livery textures (hull/misc/tail/markings + LASS) whose hidden-selection slots (16-19) verifiably match our `HIDDENSELECTION_HULL/MISC/TAIL/MARKINGS` layout on the real `vtx_MH60S` classes — they integrate as `CfgTextureSources` garage liveries with the authors credited, exactly like the existing livery entries. Decision: **no interim release** — the assets land as part of the rehab, done right, not as a stopgap on the Army airframe.
- **Hangman FLIR mount.** Their shipped `hangman.p3d` is ODOL-only; request the MLOD source from the authors, then the modeler merges it into the MH-60S geometry behind a `Hangman_show` animation source (the `ESSS_show`/`LASS_show` pattern), positioned to match the `pilotCamera` origin so the visible ball is the sensor the FLIR camera looks out of. Do NOT copy their runtime attach approach: their XEH InitPost `createVehicle`+`attachTo` script runs on every machine, so it duplicates the prop once per connected client in MP.
- **Their `initPhase` preset list is the S-configuration recipe.** The TCG classes (built on `vtx_MH60M` as a workaround for our hidden classes — not to be merged) encode a field-tested "what an MH-60S looks like" table: radar hidden, minigun sights hidden, ERFS off, MH-60M exterior parts off, MAWS tubes shown, ESSS on. Apply that recipe to our real classes during the rehab.
- **GAU-21 model replacement.** Replace our GAU-21 model with the newer, higher-fidelity GAU-21 asset already available to the team (source and contact noted internally); schedule it with the MH-60S work since the Knighthawk's `GAU21L` fits are the main consumer, and carry the change through to the MH-60M DAP mounts for consistency.
- **Attribution prerequisite:** get the authors' permission in writing (a Discord screenshot in the repo record suffices) before the assets land; credit them in the texture-source author fields and CfgPatches.

**Weapons pass (backlog, running list — added 2026-09-04).** Items queued for a dedicated Phase 5 weapons sweep: (1) **Hold-to-lase becomes the DEFAULT laser-designator behavior** (Riverman, 2026-08-31): once the separate hold keybind shipped in 0.7.9 (PR #584, modeled on the IZLID hold pattern) has soaked, the primary "Fire Laser" bind converts to press-to-lase/release-to-stop via `onActivate`/`onDeactivate`; decide then whether the toggle survives as a secondary bind (removal is a keybind-behavior change worth a changelog callout). (2) The possible master-arm-safed stuck-lase path noted on PR #584 during 0.7.9 testing. (3) The GAU-21 model replacement rides with 5.6 (above) but its DAP-mount carry-through belongs here. (4) *Shipped 2026-10 (#633, 0.8 cycle):* the M134 door-gun arcs now match the real mount limits (1.5° up / 55° down, 81° aft of abeam both sides, left gun to dead ahead, right gun 12° short), box-only like the MH-47G; the MH-60S pylon variants keep their own arcs until their pass (5.6). (5) *Shelved 2026-10-06:* a copilot turret-optics probe found the View-Gunner LOD blocker gone but the optics turret's aim limits hijack the copilot's mouse; the optics seat needs its own pass and is not a quick config change (findings in the project record).

**5.7 Debug/dev tooling.** Global kill-switch variables settable from the debug console (AH-64D: `fza_ah64_nopfsched`-style) for the HCT module hot paths; the ACE `TRACE_n/LOG` macros (already included via `main`) replace the `vtx_uh60_ui_showDebugMessages` ad-hoc global that five addons read without depending on uh60_ui; ~~formalize `uh60_misc/dev/fnc_instantStart.sqf` (currently shipped un-PREP'd) as a proper dev action that *fast-forwards the state machine rather than bypassing it* (MH-47G's `INSTANT START [TEST]` design)~~ — *done differently by HeliSim: `dev/` is gone and the quickstart drives the real Hatchet interactions, so it fast-forwards Core's state machine by construction.*

---

## Phase 6 — Process & documentation

- **README**: architecture map (addon table with one-line purposes + the dependency graph), build quickstart (`hemtt dev`), link to conventions. The current README is badges + SCons install steps.
- **CONTRIBUTING.md**: the named project laws — *shadow-not-merge* (always `class X: X` when re-opening; forward-declare foreign trees on the parent), *locality law* (every function header declares its tier), *single-declaration law* (one full base-class declaration, N deltas), *no setMass/addForce outside the FM*, macro/settings/stringtable conventions from Phase 4. Laws with names get cited in review; prose doesn't.
- **Function headers**: standardize on the ACE block (Author/Arguments/Return Value/Example) and require via PR template for touched files. Current coverage: 104/305 (34%), six addons at zero.
- **Comment culture**: adopt MH-47G's dated-rationale style for every non-obvious decision (`// CRASH FIX (2026-08-10): was 0.05 = 5× less protection than any vanilla helo`), and keep failed experiments as labeled warnings instead of deleting them.
- **PR template** with a real checklist (stringtable updated / changelog entry / tested SP + MP multi-crew); issue templates already good once filenames are fixed.
- **Docs target**: the SConstruct `docs` target references a NaturalDocs config that doesn't exist. Either port AH-64D's `naturaldocs/` project config + gh-pages workflow, or drop the target and keep docs as markdown in `docs/`. Recommendation: markdown first; NaturalDocs only if the header-coverage push (above) succeeds.

---

## Cross-check: the public issue tracker

All 17 open issues on `github.com/Project-Hatchet/H-60` (checked 2026-08-16) map onto the plan — none contradict it, several independently confirm its diagnoses. *(Refresh 2026-09-04: the tracker now carries per-phase milestones mirroring this plan; rows below marked SHIPPED closed during the Phase 0 / 0.7.9 cycle.)*

| Issue | What it reports | Where it lands in this plan |
|---|---|---|
| **#510** (confirmed) | No sound attenuation in UH60M/MH60M cockpit; suspected same cause as MH60M FLIR fullscreen breakage | **Partially SHIPPED (#617, 0.7.10):** door-gun, window and cargo seats now attenuate (turn-in muffled, turn-out raw). The copilot and troop-commander seats stay loud: not the base-class merge after all but the model — `camPos` is ruled by seat type and the View Geometry LOD has holes at those seats (the MH-47G's second mechanism). Modeler fix; config space is exhausted. |
| **#442** | Server crashes from network overload; load ramps when a pilot boards; 10 H-60s killed a 50-player server | The **Phase 0.6** part (event handlers leak on every boarding) **SHIPPED** (#577, in 0.7.9). The per-aircraft simulation cost is now HeliSim Core's: 0.8.0.1 ran every aircraft every frame (~6.5 ms each), Core 1.2.1's idle gate fixed it for cold aircraft; a server still pays for every *running* aircraft nobody owns. Remainder on our side: the `spawn`-per-frame in `uh60_misc/fnc_perFrame.sqf` and change-only broadcast of our own variables (the Network-friendly rule). |
| **#436** | `Error Nullteiler` in `fnc_getLaserCode` + frame drops | Was **Phase 0.11** — **SHIPPED** (Phase 0, Stable 0.7.9). |
| **#547** | FD mode increase/decrease keybinds do nothing | Was **Phase 0.12** — **SHIPPED** (Phase 0, Stable 0.7.9; framework-side knob fix landed in the Interaction-Framework repo). |
| **#498** (confirmed, "unable to fix") | AFM helicopter desyncs/dances on the ground for non-owner players | **Overtaken by HeliSim (2026-10): the AFM and the RotorLib brake path below no longer exist.** Re-verify ground behaviour on a dedicated server under HeliSim + `uh60_ground` with the same four-bird handoff test before closing; the hypothesis stays on record. Was: Flight-model locality — belongs with **Phase 4.5** (sfmplus boundary). **Root-cause hypothesis (2026-09-03, from FCD's four-bird dedicated-server test):** the parking brake is applied via `setBrakesRTD` (uh60_engine `fnc_wheelBrakes`) remote-exec'd **once** to wherever the vehicle is local; on ownership transfer (pilot exit/handover) the new owner's RotorLib never receives the brake state, so the simulations disagree at ground contact — explains the handover-triggered, ground-only, AFM-only signature that survived the #577 EH-leak fix. Fix shape: store intended brake state on the vehicle and re-assert on a "Local" EH; audit uh60_engine for other one-shot local-effect state while there. The MP repro rig remains the verification prerequisite; MH-47G's RTD/PhysX suspension notes (`physx.hpp`) are the best available reference material. |
| **#410** | Selecting an H-60 in editor/Zeus freezes the game momentarily | Known pattern with a documented fix in MH-47G: first load of a large uncached model is synchronous — `preloadObject` warming (their `fn_acftSetup` does exactly this). Add to **Phase 5.6** as a small task; also check `editorPreview` size. |
| **#557** | Cabin crew can trigger countermeasures/autohover keybinds | **SHIPPED** — autohover blocked from rear-crew/cabin seats (#589, in 0.7.9); issue closed. The general seat-gating pattern still lands with **Phase 4** keybind consolidation (and the planned framework countermeasure-policy migration in Phase 5). |
| **#382** | "To cabin" button sends pilot to gunner seats even when disabled | **Phase 4.4** interaction cleanup (`fnc_moveToCabin` seat filtering); related to #75. |
| **#75** | Config-driven system for seats blocking doors/ViV instead of hardcoding | The issue's own sketch is already the right shape (per-vehicle `GVAR(...)` arrays — the `ace_viv` pattern). MH-47G's two-compartment seat graph + debounced AI seat dispatch is the reference implementation. Fold into **Phase 5** as its own item. |
| **#556** (high prio) | Copilot cockpit geometry vanishes; FLIR/MFD unusable from that seat | **FIXED — validated in-game on all variants (2026-08-16), SHIPPED in Stable 0.7.8.1 (#559); issue closed.** Copilot turret-optics restoration is tracked as **#560** (View-Gunner LOD, modeler task — bundled into Xov's model pass). True root cause: the 0.7.6.9 FLIR update converted the copilot seat into an **optics turret**, and an optics turret makes the engine render the View-Gunner LOD — which `vtx_uh60.p3d` does not have — so the copilot fell back to a gutted resolution LOD (see-through console, ceiling artifact). Even an empty `class OpticsIn {};` triggers it, and partial strips are not enough (residual turret machinery — `forceHideGunner`, body/gun axes — still broke the seat and hid the get-in animation). Shipped fix: both `copilotFLIR.hpp` include sites now use the proven `copilot.hpp` turret for every variant, with `soundAttenuationTurret` carried over. To restore the copilot's turret-optics FLIR view: modeler adds a **View - Gunner (1000) LOD** (copy of View - Pilot) to `vtx_uh60.p3d`, then the include swap reverts. (Superseded earlier hypothesis, kept for the record:) Mechanism: `fnc_acftBattery.sqf` drives the `PowerOnOff` **hide animation** (`model.cfg`: `selection="PowerOn"`, `hideValue=0`, `unHideValue=0.5` — phase 0 hides) with the **local-effect** `animate` command from the per-client hct engine module: battery off → phase 0 → the `PowerOn` selection vanishes *on that client only*. Explains every report: per-viewer (local `animate`), engine-state-dependent, unaffected by AI pilots, invisible to texture repainting (Test A), absent from `getObjectTextures` (Test B). Regression source: the `67fc6a2` model edit grew the `PowerOn` selection from **392 faces (0.6.0 sources) to 707 faces** spanning 1.46×0.92×1.02 m of the cockpit (verified by parsing the MLOD sources in the private model-source repo — parser `mlod_selections.py` in session scratchpad), so hiding it now removes real console geometry instead of just lit-overlay quads. Confirm in-game with `vehicle player animate ["PowerOnOff", 1]` (console should appear instantly). Hotfix (config-only): stop driving `PowerOnOff` to 0 in `fnc_acftBattery` (panels keep their lit texture when unpowered — cosmetic cost). Proper fix: modeler prunes the ~315 wrongly-assigned faces from `PowerOn` in the MLOD source and re-exports. Secondary finding: `MFD1-4_hide` (`Screen_MFD1-4`, hidden at phase 0, `initPhase=0`) have **no SQF driver at all** — the MFD glass meshes are permanently hidden. Earlier LODTurnedIn theory was wrong (vanilla already supplies 1100; p3d LOD table unchanged). Latent related bug: `hs_esss` inserted mid-`HIDDENSELECTIONS` (index 28) vs appended in model.cfg, desyncing the stale `HIDDENSELECTION_EM_*` defines (Phase 0.4). |
| **#538** | FLIR won't lock/track vehicles ("worked 50% of the time before") | **Root-caused (2026-08-16), SHIPPED in Stable 0.7.8.1 (#559) with the MP sync follow-up; issue closed.** For the record: two layers. (a) *Why it died completely:* the 0.7.6 hotfix (`b181d94`, Apr 17 — issue filed Apr 18) moved the lock trigger to `initKeybinds.sqf:2`, whose handler **exits when `cameraView == "GUNNER"`** — the exact view the copilot uses the FLIR from; the old polling path in `fnc_handleKeyInputs.sqf:28-45` was commented out. (b) *Why it was only ever 50%:* `fnc_intersectAtPolar` returns only the surface **position**, discarding the hit object, and `fnc_setStabilization:36` then requires a vehicle within **5 m** of that point (`nearestObjects`) — fails for large vehicles (origin >5 m from hull), movers (sim-vs-visual offset), and aircraft (near-miss ray hits terrain km behind). Fix: narrow the GUNNER-view guard, return the hit object from the raycast (`_intersect # 0 # 2`) and lock it directly, keep the radius test only as a widened fallback. **Phase 0-class fix.** |
| **#439** | Hover symbology broken on UH/HH models specifically | Per-variant MFD divergence — note `vtx_HH60` is one of the duplicate-delta'd classes Phase 1 fixes. Re-test after **Phase 1**; standardizing the HUD across variants (the reporter's suggestion) matches the reference mods' one-template-many-screens pattern. |
| **#419** | First waypoint in list produces no TAC map marker | **Tabled to Phase 5 (Riverman, 2026-08-24)** after three fix attempts exposed structural issues — the FMS mixes the engine's start-waypoint-counting index system with the raw `waypoints` array, and the TAC MFD element visibility conditions cannot actually suppress drawing (marker-hiding must be done by geometry). Rides with the **#371** waypoint-system rework / **5.5** MFD pass; the verified engine findings are preserved in the project record. |
| **#523** | Mission-maker options for HMD availability + HMD damage modeling | **Phase 5.2/5.5 payoff, data source now exists**: HeliSim Core publishes the bus and damage state, so this is a CBA setting + a gate on `bmkhs_acBusOn` / the HMD hitpoint — the MH-47G "displays are consumers of the systems chain" pattern. |
| **#548** | Add/remove ERFS fuel tanks via ACE interact | **SHIPPED** (#605, #623 in 0.7.10; DAPs spawn with tanks fitted; the attach-while-carrying fix rides in 0.8 with #630). Under HeliSim the tanks' weight is Core's `Equipment` mass. |
| **#522** | Fixed-forward IZLID laser on a keybind | **SHIPPED** — press-and-hold IZLID keybind (#581, in 0.7.9) on top of the two IZLID beam-function bug fixes (#579); issue closed. The MH-47G synced-variable on/off pattern remains the reference if the CBA-event toggle ever misbehaves in MP. |
| **#371** | Better waypoint system / pod slewing / MTI | AH-64D's `fza_ah64_dms` (waypoint/route store, 3DEN attributes) is the reference architecture — **Phase 5** backlog, after the MFD slot ledger exists. |

Two takeaways: the long-standing confirmed issues either point at the root causes this plan already prioritizes (#510 → base-class determinism; #498, #442 → locality/networking) or, once actually traced, turned out to be small config/guard regressions (#556, #538 — both root-caused above). And the top community feature asks (#548, #522, #371) each have a working reference implementation in one of the two bible repos — #522 already shipped in 0.7.9, and the other two get dramatically cheaper after Phases 1–5 land.

## Sequencing, risk, and effort

```
Phase 0 (bugs)          — DONE (0.7.9).
Phase 1 (base class)    — DONE (0.7.10), as a chain of PRs with the config-dump harness.
HeliSim                 — DONE: on Main since #632 (2026-10-09), Core 1.6.0.0 since #672.
                          Ships to players as Stable 0.8.0.
Phase 2 (deletions)     — DONE (2026-10-09). The mfdDefines reconcile moved to 5.5.
Phase 3 (HEMTT/CI)      — DONE (#651-#662, #667, #668). Every later phase is lint-guarded.
Phase 4 (conventions)   — DONE except remoteExec -> CBA events, which is optional and
                          needs its own multiplayer wave.
Stable 0.8.0            — DONE (2026-12-26, #695). Hotfix 0.8.1 follows it.
Phase 5 (systems)       — NEXT, planning. 5.1 is Core's; our items are consumers:
                          5.5 slot ledger, 5.2 cautions, the HMD unification, 5.4 hoist
                          motion, 5.6 MH-60S, the weapons pass, AFCS and flight director.
Phase 6 (process)       — partly delivered; CONTRIBUTING and the README are still to write.
```

Riskiest steps and their mitigation: ~~Phase 1 (config-dump diff + spawn matrix)~~ done; ~~5.1~~ Core's; ~~4.4 (interaction inversion)~~ done, proved by the in-game dump; **multiplayer locality** (dedicated-server test of the copilot's switches and displays, ownership handoff, join in progress) remains the standing risk for every Phase 5 system and for the `remoteExec` change.

Verification infrastructure worth building once, used everywhere: the config-dump diff script (Phase 1), a **MP repro rig** mission (dedicated server + 2 clients, one non-owner operator — MH-47G's practice, which is how their hardest locality bugs were found), and the CI validators (Phase 3).

## Decisions for Riverman

1. ~~**PBO naming**~~ — **RULED (2026-08-18): `hct` stays in filenames** (`hct_h60_<component>`, implemented in the HEMTT migration); see §Phase 3.
2. ~~**Mass macro rewrite vs incremental**~~ — **RULED (2026-12-12): incremental.** A file converts when it is touched; no mass rewrite.
3. ~~**uh60_config's future**~~ — **RULED (2026-09-05, Riverman + BroBeans): a third option — uh60_config becomes the sole config owner and UH60 goes asset-only** (the AH-64D shape; see §Phase 2.5). Name unchanged for sister-team parity; ships as `hct_h60_config` under the prefix work.
4. **CCFS Pong** — easter egg or delete.
5. ~~**Localization ambition**~~ — **DONE as recommended:** English coverage delivered (#668, #673); translations are community contributions.
6. ~~**Phase 2 as one PR or a chain**~~ — **RULED (2026-10-07): a chain of small sibling PRs**, per the standing sequential-PR policy.
7. ~~**Where Phase 2 is built**~~ — **RULED (2026-10-07): on the HeliSim integration branch**; two-track branching for the 0.8 cycle (see §Status at a glance).
8. ~~**Keybind convention**~~ — **RULED (2026-12-12): `CfgUserActions` for every pack keybind.** The last two CBA keybinds moved in #673.
9. ~~**HeliSim merge criteria**~~ — **MOOT: #632 merged on 2026-10-09.** Was: what has to be true on the dedicated server before #632 squashes to Main: the MP points on the test card, Core version pinned in the changelog, and the `HELISIM_TODO.md` items triaged into "before 0.8" and "after".

---

## Addendum — legacy audit (2026-08-23)

A dedicated sweep for outdated/deprecated material left by the mod's successive authorship eras (the prefix lineage is `vxf` → `vtx` → `hct`; git shows ~24 contributor identities across four eras). Findings below are slotted into the phase where they belong. Items already catalogued in Phases 2/4 are not repeated.

### Fix immediately (Phase 0 tail — live defects) — *SHIPPED with Phase 0 (Stable 0.7.9): see PRs #570 (dev scripts/TGA packing), #572 (config typos), #578 (remote-exec whitelist) and siblings*

- **Phantom handlers.** `vtx_uh60_flir_fnc_syncTurret` does not exist but is remote-executed from `uh60_fms/fnc_interaction_waypoint.sqf:104,110` — FMS "slave FLIR to waypoint" errors silently. `vtx_uh60_hoist_fnc_getInHeli` (called from `fnc_getInHeliHook.sqf:23`) and `vtx_uh60_misc_fnc_switchTurret` (CBA event registered in `uh60_misc/XEH_postInit.sqf:12-13`, nothing raises it) are dead on one or both ends.
- **Dev tooling ships to players.** `uh60_misc/dev/` (including a ~6 KB captured session-state dump in `fnc_instantStart.sqf`) is packed into the released PBO — the build has no exclude list. Also ~48 MB of source `.tga` files pack alongside their `.paa` equivalents because `tools/buildExtIncludes.txt` includes `*.tga`; this is most of `uh60_misc`'s PBO weight.
- **Unguarded debug output**: `uh60_misc/fnc_fold.sqf:74` systemChats the fold time to players on every fold.
- **`H60_SFX` remote-exec gap.** Its `CfgFunctions`-registered sound functions are `remoteExecCall`'d by name from `uh60_engine` with no `CfgRemoteExec` whitelist entry — works on default servers, fails on locked-down ones.
- **Config typos with runtime effect**: unquoted classnames in arrays (`magazines[]={60Rnd_CMFlareMagazine}` at `UH60/config/cfgVehicles.hpp:296`); `UH60/cfgSetting.hpp:5` declares `main_addon = "UH60"` but the CfgPatches class is `vtx_uh60`, so the CBA version-dependency check never fires.

### Fold into Phase 2 (delete first)

- Orphan function files beyond the existing list: `uh60_cas/fnc_registerCaution.sqf`, `uh60_cas/fnc_shutdown.sqf` (references nonexistent `fnc_hitEH`) — *still open*; ~~`uh60_engine/fnc_acftSoundController.sqf`~~ *gone with the addon*; ~~`uh60_jvmf/fnc_initDialog.sqf`~~ *deleted in #638*; `uh60_weapons/fnc_handleDamage.sqf` (dead, contains `hint` debug and a top-level pylon-arming dev harness — delete with prejudice) — *still open*; ~~`uh60_misc/dev/*`~~ *gone*; ~~`UH60/config/MFD/Components/horizon.hpp`~~ *gone in Phase 1*.
- Dead stringtable keys: all 5 in `uh60_mfd` (whole file removable), 2 in `uh60_fd`, 3 in `uh60_hoist`, 1 each in `ace_viv`/`UH60`, plus the 4 fold-complexity keys whose feature is disabled at every layer (`uh60_misc/XEH_preInit.sqf:6` comments out its own initSettings include; the only consumer is commented out in XEH_postInit).
- The custom loading screen: `RscDisplayLoadProjectHatchet` is registered in config but its `fnc_loadingScreen` is never PREP'd — and the engine never instantiates a renamed load display anyway. Wire it properly or delete class + function + `data/splash/construction.paa`.
- Abandoned NVGHUD/HDTS wiring: the include is commented out in `uh60_anvishud/config/cfgVehicles.hpp:42-58` while the whole `config/NVGHUD/` tree ships and `uh60_config` still delta-inherits `class NVGHUD` in 6 places from classes that no longer exist.
- Commented damage-rvmat swap lists in `UH60/config/cfgVehicles.hpp:302-324` reference ~10 nonexistent rvmats; the two that do exist are referenced only from those comments (orphan assets).
- ~~`.travis.yml`~~ *deleted in #638* (already listed) — note it also pinned Python 3.4 and invokes `tools/config_style_checker.py`, which doesn't exist; the GitHub Actions `validate` job is commented out and references three validators (`config_style_checker`, `stringtable_validator`, `return_checker`) that don't exist either. Delete or restore as a pair with Phase 3's real CI.
- Dead A2-era config properties: `typicalCargo[]` (5 sites, ignored by Arma 3), `soundEngineOn*[]` dummy-sound arrays in `H60_SFX` with two older commented generations beside them, empty `FalconDED` font family in `UH60/config.cpp:35-40`.
- The `vxf_core` runtime migration warning in `main/XEH_postInit.sqf:10-13` (two framework generations old) and its sibling "delete if framework ever gets updated" workaround block.

### Fold into Phase 3 (build)

- ~~Build excludes: strip `dev/` folders and `*.tga` from packing~~ — *done in Phase 0 (#570): `*.tga` is out of `buildExtIncludes.txt` and `dev/` is gone.*
- `script_version.hpp` ships a hardcoded stale `BUILDHASH ea0e3438` and `RELEASENAME HATCHET-ARMA-2.20` — generate at build time or drop.
- `SConstruct` computes `cfgConvertArg` (deliberate garbage value) and never uses it; `.gitignore`/`.vscode` still carry `.hemtt` remnants from the abandoned first HEMTT attempt.

### Fold into Phase 4 (conventions)

*Status 2026-12-12: the branding, version-gate, settings-API and hardcoded-English items below were closed by #668 and #673. The `spawn`+`sleep` leftovers and the ACE-internals item were not part of Phase 4's scope and were not re-audited; check them against the tree before planning work from this list.*

- The `vtx`→`hct` rename is half-done in *presentation*, not just filenames: `script_mod.hpp` `PREFIX vtx` renders every launcher entry as "vtx - …", the launcher logo is `logo_vtx_ca.paa`, and every stringtable declares `<Project name="VTX">` with `STR_VTX_*` keys. Decide how much of the visible branding moves to Hatchet within the frozen-classname constraint.
- Version-gate fossils: `uh60_flir/fnc_setup.sqf:73-90` branches on `productVersion >= 2.07` (mod requires 2.12 — the else branch is unreachable); `uh60_sfmplus` `requiredVersion = 1.0`; `uh60_aar` `requiredVersion = 1.62` + OFP-era `version=1`; `H60_SFX` `requiredVersion = 0.1`.
- CBA settings API drift: `CBA_fnc_addSetting` (13 calls) vs internal `CBA_Settings_fnc_init` (7 calls, three casings), mixed within single files (`uh60_anvishud/initSettings.sqf`).
- `spawn`+`sleep` scheduling leftovers where CBA helpers exist: hoist winch loops (no sleep at all — being fixed on `fix/hoist-raise-lower`), `uh60_doorguns/fnc_fired.sqf`, `uh60_misc/fnc_perFrame.sqf:12` (spawns a script per keypress-frame to defer one frame), `uh60_mfd`/`uh60_weapons` `fnc_handleDamage` sleep chains, `fnc_quickstart.sqf`'s 34-line sleep script.
- ACE integration reaches into internals: `uh60_weapons/fnc_hellfireGuidanceInit.sqf:140-166` hand-inlines `ace_missileguidance` PFH state (unversioned internals — breaks whenever ACE restructures `_args`); `uh60_flir/fnc_mfdWaypoint.sqf:41` reads raw MicroDAGR variables unguarded while `uh60_fms` uses the public API correctly; `ace_viv/XEH_postInit.sqf:35,48` registers unload actions on class `All`; `:43` has an `if (count _cargoList < 0)` branch that can never run.
- Hardcoded English where stringtable keys already exist (hoist ACE actions/config/keybinds, `"UH-60M Blackhawk"` CBA category in two addons, all 3DEN attributes, JVMF's ~30 `ToDo: Localize` markers).

### Fold into Phase 5 (systems)

- **5.1 addendum:** `uh60_sfmplus` defines functions as wrappers around `call compile preProcessFileLineNumbers`, so `fnc_engineController` re-reads and recompiles its file from the PBO on every call — per frame, per helicopter. Converting sfmplus to normal PREP compilation is a free flight-model perf win and should ride with the engine consolidation. Its `XEH_PREP.hpp` is also included twice (preStart and preInit).
- Six copies of a hardcoded hoist position `[1.405, 2.03, 0.45]` (one drifted to `…2.031, 0.49`) stand in for a missing model memory point — goes with the 5.4 hoist rewrite plus a modeler request.

### Fold into Phase 6 (process/docs)

- Attribution is effectively absent: `AUTHORS.txt` is a lone UTF-8 BOM (empty since 2021); 22 of 24 CfgPatches have `author = ""`; the only real credits are a frozen text page inside the MFD config (`uh60_mfd/config/MFD/pages/ccfs_menu_draw.hpp:95-104`) that disagrees with git history. Regenerate AUTHORS from git (mind the duplicate identities), populate CfgPatches via a macro, and make the MFD page include it or drop it.
- Public metadata drift: README badge says 0.7.6.0 vs actual 0.7.7.4; `CHANGELOG.md` is 8 dev releases behind `CHANGELOG-DEV.md`; `meta.cpp` is empty (no Workshop publishedid); two different Discord invites (README vs issue templates) and two different repo URLs (`H-60` vs `public_h-60`) in circulation; issue-template filenames contain stray spaces and `config.yml` points at a misnamed file.
- Third-party-era corners to document (not necessarily change): `uh60_aar`'s `USAF_Hatchet_AAR` CfgPatches class predates every project convention; `uh60_jvmf`'s cTab hook hardcodes a specific community fork's icon table behind `__has_include` logic whose branch order looks inverted (`fnc_ctabToJvmf.sqf:13-17`) — verify intent before touching.

---

## Reference update — MH-47G drop (2026-08-23)

A new snapshot of the MH-47G reference landed (extracted to `PGS MH-47G\_new-2026-08-23\`; the old tree is kept beside it for diffing). Structural changes there: their satellite hatchet addon was merged into the core (with a compatibility CfgPatches stub and the function tag preserved), and the model PBO was renamed for naming accuracy — not split for decoupled iteration. **Verdict for this plan: every pattern Phase 5 cites is still their design of record — the ordered systems pass, publisher closures, flat WCA table, hoist chain, INSTANT START, and linearInterp are all intact.** What changed is additive; fold the following in:

**Immediate (Phase 0-grade)** — *SHIPPED (PR #579, 2026-08-24):*
- Our IZLID beam function has two live bugs, independently found and fixed in their port of it: `uh60_weapons/fnc_irLaserPFH.sqf:54` filters self-hits against `_aircraft`, which is never defined (params declare `_vehicle`), and line 60's final draw starts from the walked-forward segment position instead of the true origin. When fixing, also adopt their sync change: on/off as a synced vehicle variable instead of our CBA membership-toggle event, whose double-fire can invert state in MP.

**Phase 1 / issue #510 (cockpit attenuation):** they added an `AttenuationsEffects` cabin-EQ class and recorded that a missing View Geometry LOD **silently disables attenuation entirely** — a second candidate mechanism for #510 beside the base-class collision. Check the H-60 p3d's View Geometry LOD before concluding the config diff explains everything.

**Phase 3 (PBO rename):** three hard-won rules from their merge, applicable to our `hct_h60_*` rename: keep an empty CfgPatches stub for any retired PBO name so existing `mission.sqm` `addons[]` entries keep loading; never name the host addon in a merged config's `requiredAddons` (engine circular-dependency hard stop); keep function-registration tags stable across moves — only `file=` paths change.

**Phase 4 (conventions):**
- Audit for unprefixed classnames: an identically named class in another Workshop mod let load order decide whose animation posed both mods' units. Everything reachable by name (sounds, actions, crew classes) needs the `vtx`/`hct` prefix.
- ACE law, now documented on their side and citing our hoist as the correct precedent: never re-open `ACE_SelfActions` colon-less in config — it shadows the ACE-inherited actions (they lost seat changing on every seat). Register via `ace_interact_menu_fnc_addActionToClass` at runtime.
- `vtx_uh60_flir_camera` being a bare missionNamespace global is now a cross-mod hazard in the wild: their EOS sniffs it and had to add a distance guard against hijacking. Move FLIR camera state to per-vehicle variables when the FLIR is next touched.

**Phase 5.1 (systems pass):** two additions to adopt: (1) logic that runs on every client must derive randomness deterministically — they hash an already-synced timestamp instead of calling `random`, so every machine rolls the same result; (2) the rotor-brake interlock pattern: gate the actuator (`engineOn`), not the state machine — the scripted layers keep "running" while the real engine stays off, and airborne state ignores the brake so it can never kill engines in flight. Also: scripted damage effects must not call `setHitPointDamage` (it wipes bullet-hole visuals) — latch a damage-at-event variable instead.

**Phase 5.2 (WCA):** analog-derived rows get hysteresis closures (a callable owning its own latch, e.g. trip >880 / reset <855) so a hovering value can't re-ring the tone every tick; a red-edge tracker snaps the MFD to the caution page only on a *new* red (set-difference via `arrayIntersect`); a `wcaTestAll` variable forces every registry row on for display testing.

**Phase 5.3 (performance tables):** their original 3-row cruise table "read 20-30 points high"; the fix was 6+ rows and a speed column sourced from the aircraft TM's charts. Build ours at that density from TM 1-1520-280-10 from the start.

**Phase 5.4/5.7:** the hoist's self-rechaining `waitAndExecute` is now their formalized house idiom (named chain block + segment constant + guard-`exitWith` that clears the running flag + unconditional tail re-arm + a slow PFH whose only job is re-arming a dead chain) — five instances. Adopt the same shape and contract as the H-60 convention when Phase 5.4 rewrites the hoist. Their deploy is `remoteExecCall` (unscheduled) specifically because a scheduled VM suspension between `createVehicle` and `ropeCreate` let the hook free-fall.

**Phase 5.5 (MFD):** copy their slot-ledger artifact form — a dated, per-subsystem claims table for every `user*`/`userText` slot at the top of the instruments function, plus the `mfdMaxUserValues` requirement note. Their per-screen MFD families are generated by a script, not hand-cloned — do the same for our four screens (Xov's MFD tool may cover this). Model for new pages: their RWR scope consumes an existing threat feed with zero new script — prefer second consumers of existing feeds over new plumbing.

**Confirmed non-goals:** pylon camera pods (they built and deliberately killed theirs — a shared scripted gimbal supersedes single-seat pods) and their SFM ground taxi (still heavily WIP on their side).
