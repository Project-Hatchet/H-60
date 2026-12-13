# H-60 Phase 4 — Convention Unification

**Prepared:** 2026-12-12 · **Status:** in progress. WP1 (CI rule) and WP2 (tidy, #673) are merged; #672 is merged; WP0 baseline taken at Main `1cd27c3` (`docs/phase-4/proof/`); WP3's name check is in `tools/validate_tree.py` (`core-names`). WP4 is merged (#675, Main `4e09ccf`): the cockpit moved into a new `h60_hatchet` addon (the AH-64D's cockpit-addon shape, ruling R8), proved identical to Main by the in-game dump (`docs/phase-4/proof/wp4-inversion.md`). WP6 (this refresh) is done. Open: WP5 only, waiting on ruling R4. The no-default conversion is ruled convert-when-touched (R7).
**Prerequisites met:** Phase 3 is delivered. HEMTT builds the pack, CI runs on Linux, changelog entries are per-PR fragments, SCons is retired, and `hemtt check --pedantic` reports zero warnings.
**Release:** Phase 4 is not tied to a version. Work packages may ship in 0.8.0 or later; section 7 says which, and why.
**Reader copy:** none yet; render a plain-English PDF beside this file when the phase ships.

---

## 1. Objective

Finish making the pack one codebase with one way of doing each thing, so that Phase 5 systems work lands on a base that does not surprise anyone. Most of what the master plan listed for this phase was delivered early by the H-60 overhaul (#668). What remains is three structural items and a short tail. Nothing in this phase is meant to change what a player sees, with one deliberate exception (WP5).

## 2. Target end-state

| Today (Main `be8d27b`) | After Phase 4 |
|---|---|
| The common base's cockpit config names 69 functions that belong to other addons, while `h60_config` requires only the asset PBO | Each system addon adds its own switches to the base class. `h60_config` names no function outside itself and `h60_main` |
| 158 direct reads of HeliSim Core's `bmkhs_*` names in 16 files outside `h60_helisim`, some with defaults and some without, checked against nothing | The same reads, each one a name listed in Core's published reference, read the way Core's guide says. CI flags a name Core does not publish |
| 27 `remoteExec`/`remoteExecCall` sites in six addons; servers with a strict remoteExec whitelist break the hoist, FLIR, FMS and MFD | CBA events throughout. No `remoteExec` left in the pack |
| Zero HEMTT warnings, held by convention | Zero HEMTT warnings, held by CI: a new warning fails the build |
| Two settings APIs (3 calls on the old one), 2 CBA keybinds beside the engine's controls menu, 3 hardcoded display names | One of each |
| 27 of 330 SQF files use the `GVAR`/`FUNC` macros; 927 function calls written out in full | Unchanged in bulk. The convert-when-touched rule is written down and checked on changed files only |

## 3. What Phase 3 and #668 already delivered

Recorded here so nobody plans it twice. Each row was measured on Main `be8d27b`.

| Master plan item | State |
|---|---|
| 4.1 One function style | **Done.** 19 addons on CBA `PREP`. `h60_sounds` converted. `h60_helisim` is the one deliberate exception: it follows HeliSim Core's pack template (`CfgFunctions`, `fn_*.sqf`) so a HeliSim author reads it like any other pack |
| 4.2 One settings idiom | **Nearly done.** Six `initSettings.inc.sqf` files, JVMF's setting moved. Tail in WP2 |
| 4.4 Truthful `requiredAddons` | **Edges done** (the dependency-truth commit of #668; `h60_aar` renamed and gated). The base-to-leaf inversion is not: WP4 |
| 4.5 Core boundary | **Already exists on Core's side** (Brad, 2026-12-12): the published variables are Core's documented interface, listed in "Reference - what Core publishes" in Core's `docs/AIRCRAFT_GUIDE.md`. No pack-side reader is needed. What is left is an audit: WP3 |
| 4.6 Localization | **Mostly done.** 20 of 28 addons have a stringtable, 291 English keys. Tail in WP2 |
| 4.7 Keybind convention | **Decided in the code:** `CfgUserActions` everywhere. Tail in WP2; the ruling is recorded in section 8 |
| Branding (`vtx` to `hct`) | **Done** by ruling of 2026-11-15: every identifier is `hct_*`, categories read "Hatchet H-60" |
| Version-gate fossils, dead code | **Done** in #668 |

## 4. Facts established for this plan (2026-12-12)

- **The inversion is concentrated.** 62 of the 69 leaf references sit in one file, `h60_config/config/cfgVehiclesParts/cfgHctCockpit.hpp`. The rest: `cfgHct.hpp` (5), `edenAttributes.hpp` (2). By owner: `h60_helisim` 56, `h60_misc` 11, `h60_weapons` 1, `h60_ground` 1.
- **The pattern already exists in the tree.** #668 moved the door-gun seat interaction out of the base into `h60_doorguns` as a re-open of the base class, proved with a config compare showing zero value changes.
- **Core reads cluster too.** Outside `h60_helisim`: developer tools 59 (`fnc_devPanel` 36, `fnc_quickstart` 23), `h60_cas` 30, the cockpit config 12, `h60_fms` 8, `h60_sounds` 4, and single reads in `h60_hoist`, `h60_flir`, `h60_misc`. The 15 in `h60_ground`'s taxi scripts are deleted by #672.
- **Core's contract for reading its state** (Core `docs/AIRCRAFT_GUIDE.md`, "Things that will catch you"): Core seeds every declared variable when the aircraft initialises, so a pack reads `_heli getVariable "bmkhs_x"` **with no default**; a declared variable that is nil is a Core bug and a default would hide it. Values marked *only if declared* may be nil on an aircraft that does not declare them. This is the opposite of rule 6 in our `docs/ARCHITECTURE.md` ("read `bmkhs_*` with a default"), which #668 applied across the pack.
- **#672 follows Core's rule, not ours.** When it merged Main it kept its own HeliSim glue files, so the defaults #668 added there are gone again. Under Core's contract that is correct, not a regression. What it also dropped is ours to weigh: the null guard in `fn_setup` and the per-frame aircraft registry with its per-class caches, which are performance and robustness items, not part of the contract.
- **`remoteExec` by addon:** `h60_hoist` 12, `h60_mfd` 5, `h60_flir` 3, `h60_fms` 3, `h60_misc` 3, `h60_cas` 1.
- **`hemtt check` cannot fail on warnings by itself.** It exits non-zero on errors only. The CI rule has to read its output.
- **Lint exceptions in force** (`.hemtt/lints.toml`): unused external classes are allowed because forward declarations pin class order; padded macro arguments are suppressed per config file. Both stay.

## 5. Work packages

Each is its own PR unless noted. Order is in section 7.

### WP0 — Verification harness (no new code expected)

Reuse what Phases 1 to 3 built: `tools/config_dump` in game (the authority), `tools/config_flatten.py` offline, `tools/class_matrix.sqf`, `tools/validate_tree.py`. Add one thing: a saved dump of Main at the commit Phase 4 starts from, kept under `docs/phase-4/proof/`, so every structural PR compares against the same baseline.

### WP1 — CI holds the line

- The `hemtt` job fails when `hemtt check --pedantic` prints any `warning[` line. Implemented in the workflow by capturing the output; no change to HEMTT's config.
- A `validate_tree.py` check, on files a PR changes only: a new hardcoded `hct_h60_<addon>_fnc_` call inside that same addon should be `FUNC()`. Report-only at first; it becomes a failure once the tree has been walked once.
- Tooling only. Admin push.

### WP2 — Small tidy

One PR, no behaviour change, proved by an identical config dump:

- The three `CBA_Settings_fnc_init` calls (`h60_ace_viv` 2, `h60_main` 1) move to `CBA_fnc_addSetting`. Setting names do not change, so nobody's settings reset.
- The two remaining CBA keybinds (`h60_flir` fullscreen camera, `h60_ui` Help) move to `CfgUserActions` (ruling R2). Players rebind two keys; the fragment says so.
- Hardcoded `displayName`s: the two in `h60_weapons` (APKWS AI fire modes) get the existing stringtable key. The count of three in section 2 was by file, not by name: `h60_config`'s are commented out, and `h60_helisim`'s 42 are the control position names in `helisim_controls.hpp`, which #672 edits. Those move to keys after #672 merges, with WP3.
- Tab indentation in the 70 affected SQF files is **not** part of this PR: it would touch a fifth of the tree for no gain. Convert when touched.

### WP3 — Read Core the way Core says

Core already provides the boundary this item asked for, so there is no reader to write. One audit PR instead:

- Every `bmkhs_*` name the pack reads is checked against Core's published reference. A name that is not listed is either a pack mistake or something to raise with Brad.
- The pack adopts Core's reading rule: no default on a variable Core always seeds; a default only where the reference marks the value *only if declared*, and on reads that can run before the aircraft is initialised (guard those with `bmkhs_initialised` rather than a default). Rule 6 in `docs/ARCHITECTURE.md` is rewritten to say this (ruling R5).
- A `validate_tree.py` check lists every `bmkhs_*` name read in the tree and fails on one that is not in a checked-in list taken from Core's reference at the vendored commit. The list is refreshed whenever `include/bmkhs_helisim` is, so a Core rename shows up in CI on the PR that updates the headers, not in a tester's game.
- The developer panel and the automatic start are covered by the same check; they need no exemption now that nothing is being wrapped.
- Offered to Brad, his call: restoring the aircraft registry, the cached config reads and the `fn_setup` null guard that #672 dropped. They cost nothing against Core's contract.
- **After #672 merges.**

### WP4 — Break the base-to-leaf inversion

> **As built (#675):** not the design below. By ruling R8 the base's interaction config moved whole into one new addon, `h60_hatchet`; the systems did not each take their own switches. The two Eden attribute expressions stayed in the base as a recorded exception. Record: `docs/phase-4/proof/wp4-inversion.md`.

- The switches in `cfgHctCockpit.hpp` that call another addon's function move to that addon, added to the base class by a re-open, the same pattern as `h60_doorguns`. `h60_helisim` takes its 56, `h60_misc` its 11, `h60_weapons` and `h60_ground` one each.
- `h60_config` keeps only what the geometry owns: interaction points with no function, and its own two.
- Load order decides the order of the Hatchet interaction list, and the first matching point wins. The proof therefore compares the **resolved interaction list per variant**, not just values: `config_flatten` before and after must show the same entries in the same order, and the in-game dump must agree.
- No player-visible change. Proved, not play-tested, though one cockpit pass per variant is cheap insurance.
- **After #672 merges**, and before Perk rebases his FMS work, since it moves cockpit config.

### WP5 — `remoteExec` to CBA events

The one work package that changes behaviour on purpose.

- The 27 sites become CBA events: target events where one machine must act (the aircraft's owner), global events where everyone must see it. Handlers register in each addon's `XEH_preInit`.
- Order by exposure: `h60_hoist` (12) first as its own PR, then `h60_mfd`, `h60_flir`, `h60_fms`, `h60_misc`, `h60_cas` together.
- `CfgRemoteExec` entries the pack adds for its own functions are removed once nothing uses them.
- Needs a multiplayer tester wave on a dedicated server, including a join-in-progress client and a server-owned aircraft with an AI pilot. See section 9.

### WP6 — Plan and document refresh

- `docs/IMPROVEMENT_PLAN.md`: Phase 4 rewritten to match section 3 of this file; the status table and the Phase 3 entry updated; the frozen-names language replaced by the 2026-11-15 ruling.
- `docs/ARCHITECTURE.md`: rule 6 rewritten to Core's reading rule (WP3), and the "systems add their own switches" rule added to the layering rules.
- Docs only. Admin push. Can go first.

## 6. Out of scope

- A mass rewrite of the 927 longhand function calls. The rule stays convert-when-touched.
- Translating the stringtables. Coverage is the Phase 4 goal; languages are community contributions.
- Anything in Phase 5: AFCS and flight director, the caution registry, the weapons split and DAP rocket zoning, MFD infrastructure, the MH-60S.
- Compatibility aliases for the old `vtx_*` weapon and magazine names. Ruled out on 2026-11-18 and again on 2026-12-12.

## 7. Order, branches and releases

Branches cut from Main with `--no-track`, one PR each, a changelog fragment on every PR that touches `addons/` unless labeled `Release Notes: Ignore`.

| Step | Work package | When | Rides 0.8.0? |
|---|---|---|---|
| 1 | WP6 plan refresh, WP1 CI rule | Done | Yes. No effect on the mod |
| 2 | WP2 small tidy | Done (#673) | Yes. Proved neutral; two rebinds announced |
| 3 | WP0 baseline dump | Done (Main `1cd27c3`) | n/a |
| 4 | WP3 Core read audit | Done | Yes. Small, and it turns the next Core rename into a CI failure |
| 5 | WP4 inversion | Done (#675) | Yes. The proof is clean |
| 6 | WP5 CBA events | After WP4 | Only if the Stable date leaves room for a full multiplayer wave. Otherwise it leads 0.8.1 |

Reasoning for the last row: 0.8.0 already asks testers to verify a new flight model, new ground handling and a reworked FLIR. WP5 is a network change that only shows in multiplayer. It deserves its own attention.

## 8. Rulings and open items

**Ruled**

- R1. Phase 4 is not tied to 0.8.0; work packages ship when proved (Riverman, 2026-12-12).
- The `vtx` to `hct` rename stands, with its one-time breaks announced in the 0.8.0 notes (2026-11-15, 2026-11-18).
- `h60_helisim` keeps Core's pack template as the one exception to the function-style rule.
- R2. Keybind house rule: every pack keybind lives in the engine's controls menu (`CfgUserActions`). The last two CBA keybinds move in WP2 (Riverman, 2026-12-12).
- R3. The developer panel and the automatic start keep their direct `bmkhs_*` reads (Riverman, 2026-12-12). Moot since R5: every part of the pack reads Core directly.
- R7. The 68 reads outside `h60_helisim` that still carry a default are not converted in bulk. Each is brought to Core's reading rule when its file is next touched; rule 6 in `docs/ARCHITECTURE.md` now states Core's rule so no new defaults are added (Riverman, 2026-12-12). This closes WP3: the audit found no gameplay read of a name Core lacks, the five dead names in the developer panel were fixed in #674, and the `core-names` check holds the line.
- R8. WP4 takes the AH-64D's structure, not the one section 5 describes: the base's interaction config moves whole into one new addon, `h60_hatchet`, in place of each system re-opening the base. Chosen for parity with the Apache, so its authors find a layout they know (Riverman, 2026-12-12). One new PBO; no existing name changes.
- R5. No pack-side reader. Core's published variables are its interface, and the pack reads them by Core's rule (Brad via Riverman, 2026-12-12).

**Open, for Riverman**

- R4. Whether WP5 targets 0.8.0 or 0.8.1, once a Stable date exists.

**Open, for Brad**

- R6. Whether he wants the registry, caches and null guard back in the HeliSim glue (WP3, last bullet).

## 9. Verification and acceptance

| Work package | Proof |
|---|---|
| WP1 | A scratch PR with a deliberate warning fails the `hemtt` job; removed, it passes |
| WP2 | Config dump identical except the three display names now resolving through keys; existing settings keep their values after the update |
| WP3 | Config dump identical; validator reports no `bmkhs_` name missing from Core's reference; no script error in the log from a cold spawn through the 23-step automatic start; caution panel, FMS fuel pages and APU sound behave as before in one single-player pass |
| WP4 | Resolved interaction list identical in content and order for every variant, offline and in game; `h60_config` contains no leaf function name; one cockpit pass per variant |
| WP5 | Dedicated server, two clients plus one joining in progress: hoist from pilot and crew chief with a player pilot and with an AI pilot; FLIR lock seen by both pilots; FMS waypoint and JVMF send; MFD page sync. Repeated with a strict `CfgRemoteExec` whitelist in the mission |
| All | `hemtt check --pedantic` at zero warnings, `validate_tree.py` passing |

## 10. Do-NOT list

- Do not rename any identifier. The one break has been taken; names are frozen again from 0.8.0.
- Do not change `$PBOPREFIX$` contents or file paths. Folder names and shipped paths are still different things.
- Do not start WP3 or WP4 before #672 merges.
- Do not remove a forward declaration to satisfy a lint. They pin class order, and class order is turret order.
- Do not mix a behaviour change into a PR whose proof is "the config dump is identical".
- Do not change HeliSim Core's settings from pack code. (Casual mode is gone in Core 1.6; the developer panel may show Core's input settings, read-only.)
- Do not add anything for the MLASS.

## 11. Risks and mitigations

| Risk | Mitigation |
|---|---|
| WP4 reorders the interaction list and a switch stops responding | The proof compares order, not just content; one cockpit pass per variant |
| Removing a default exposes a variable Core does not seed | That is the point of Core's rule: it surfaces as a script error in the WP3 pass and goes to Brad as a Core bug, before testers see it |
| WP5 breaks the hoist in multiplayer | Hoist goes first as its own PR with its own wave; the old path is one revert away |
| The warning gate blocks a contributor on a lint they cannot fix | Per-file suppression with a comment is allowed in review; the gate is on new warnings only because the tree is at zero |
| Phase 4 work delays 0.8.0 | Section 7: only proved-neutral work rides the release, and anything unproved waits for 0.8.1 |

## 12. What this phase hands to Phase 5

- A base class that names no system function, and one place for cockpit switches: the AFCS panel, the caution registry and the weapons split add their interaction points in `h60_hatchet` and keep their logic in their own addon.
- A CI check that names every Core variable the pack depends on, so the AFCS and flight director work finds out about a Core rename from a failed build.
- A network layer on CBA events, which the FMS revamp and any new crew-shared system inherit. (Only once WP5 lands; until then new systems should use CBA events themselves and not add `remoteExec` sites.)
- A build that fails on the first new warning.
