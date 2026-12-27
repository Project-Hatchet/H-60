# Web displays: rebuilding the MFD pages, PFD first

**Prepared:** 2026-12-26 · **Status:** proposed, nothing built. Open rulings are in §9.
**Part of:** Phase 5.5 (MFD infrastructure) of `IMPROVEMENT_PLAN.md`. Not tied to a version until §9 R2 is ruled.

## 1. Objective

Move the H-60's display pages from engine vector config (`class MFD` bones and draw classes) to pages drawn by a browser and shown on the screen glass. The pages are designed in MFD Studio and drawn by one renderer that the H-60 shares with the Hatchet H-1 (UH-1Y and AH-1Z), which already flies this way.

The PFD goes first. Every later page follows the same steps.

**Why rebuild and not convert.** The current pages are hand-written config (about 8,800 lines in `addons/h60_mfd/config`). MFD Studio cannot open config, only its own project files, and the web page is built from that project file. So there is nothing to export. A rebuild also lets each page be drawn to the TM figures and clears the display defects found during the 0.8.0 docs pass.

**What we gain.**

- A page change is seen in the browser at once, and in game after a build. No hand-edited coordinates.
- No engine drawing limits: polygons with more than four points, real fills and clipping, colour per element, any text size.
- One page design serves all four screens.
- No more art baked into textures to work around the engine (for example the caution box borders in `EICAS.paa`).

## 2. How a web display works

1. Each screen keeps its `class MFD` entry, but the entry draws one thing: a rectangle covering the glass, textured with the picture of a browser control.
2. The browser loads one generated HTML file from the PBO. That file holds the renderer, the page designs as data, and the display font.
3. A script sends the display values to the page as one JSON message, about 30 times a second.
4. The page draws on a canvas. Art that never changes is painted once and cached; only moving parts are redrawn.

Facts from the H-1's flights (2026-12-21) that this plan relies on:

- Four browsers cost no measurable frame rate there.
- The browser pictures are per client and shared by every aircraft on that client, so only the aircraft the player is crewing is lit.
- A page fed faster than it draws falls seconds behind. The feed runs on a clock, not every frame.
- A camera picture goes in a picture control behind the browser; one placed after the browser does not draw.
- HEMTT cannot parse the browser script command, so it is compiled from text once.
- The browser control needs game version 2.20.

## 3. Target end-state (for the PFD)

- The PFD on all four MFDs is a web page, in its three formats (HSI, ARC, HVR), drawn to TM 1-1520-280-10 para 2-72.
- The other pages are untouched and still vector pages. Web and vector pages sit side by side on the same screen, chosen by the page number as today.
- The scripts that compute the display values are unchanged. The page reads the same slots, by the names in the slot ledger (`addons/h60_main/script_macros.hpp`).
- The bezel keys are unchanged. They are model click points.
- The renderer and the build script exist in one place and both aircraft projects use them.
- `addons/h60_mfd/config/MFD/pages/pfd/` (about 1,400 lines) is deleted.

## 4. What is shared and what stays in each mod

| Shared (one copy) | Per mod |
|---|---|
| The renderer (`renderer.js`): draws every element type | The page designs (MFD Studio project) |
| The build script: project file in, HTML page out; stops on any element or option the renderer cannot draw | An aircraft profile: screen shape, font, slot count, which slots carry special meanings |
| The picture comparison tests (renderer against the Studio's own drawing) | The generated page, committed |
| Runtime pieces: the display class, the feed function, the browser command helper | Which screens exist, page selection, any camera picture |
| The MFD Studio copy and its patches | The feed's extra fields (for the H-60: heading, pitch, bank, vertical speed, waypoint distance) |

Both mods already paste the scripts into one HTML file at build time, so sharing happens at build time: the mod's build reads the shared renderer and writes its own page.

Things in today's renderer that are specific to the H-1 and must move into the profile before the H-60 can use it: the page object's name, the airspeed digit slots, the hover mode slot, the fixed count of 100 value slots (the H-60 has 109), the target sight page, and the airspeed drum table in the build script.

## 5. Work packages

### WP0: harness and spike

Proves the technique in the H-60 before any page is drawn.

- Raise `REQUIRED_VERSION` from 2.12 to 2.20.
- Spike branch (not for merge): one web display on MFD 1 showing a test card, fed with the live slots.
- Measure frame rate with four browsers running and the FLIR picture-in-picture open. The H-60 has a known cost there that the H-1 does not.
- Check the picture on the glass: aspect, brightness against the vector pages, sharpness at 1024 against 2048 texture size.
- Capture the reference set: screenshots of today's PFD in fixed states (each format, flight director on and off, low fuel, radar altimeter in each range), and the list of TM figures the new page is drawn to.

**Done when:** frame cost and picture quality are written down in `docs/phase-5/proof/` and Riverman has seen the test card in the cockpit.

### WP1: the shared kit

Done in the shared repository and the H-1 repository, not here.

- Move the renderer, the build script and the picture comparison tests to the shared home (§9 R1).
- Replace the H-1's fixed names and slots with a profile file.
- Move the runtime pieces (display class, feed function, browser helper) to a shared addon.
- Switch the H-1 to the shared kit.

**Done when:** the H-1's generated page is identical before and after, and its picture comparison passes unchanged.

### WP2: the H-60 profile and the PFD design

- H-60 profile for MFD Studio: screen shape measured from the corner points, class names, our display font.
- A small tool writes the Studio's data rows from the slot ledger, so the ledger stays the one source for slot names and numbers.
- Draw the PFD in the Studio: attitude ball with pitch ladder and roll scale, airspeed, barometric and radar altitude, vertical speed, flight director cues, heading in the HSI, ARC and HVR formats, the waypoint track, wind, the power pod, the stabilator readout and the fuel variants (with and without auxiliary tanks).
- The three formats and the fuel variants become element gates on the same slots the vector page uses today.

**Done when:** the design builds, or the build stops only on the gaps listed for WP3.

### WP3: renderer gaps

The build script names every element type or option the renderer cannot draw. Each gap is one small change to the shared kit with a new state in the picture comparison. Expected for the PFD, to be confirmed by WP2:

- A generated pitch ladder and roll arc (today the renderer only moves hand-drawn art with pitch and roll).
- A heading scale that shows part of the circle (ARC format); only the full circle is supported.
- Colour that follows a value (fuel readout yellow at or below 200 lb).
- A dial with a pointer for the radar altimeter, if the gauge arc does not fit.

**Done when:** the PFD builds with no stops and the picture comparison passes for both aircraft.

### WP4: wiring in the H-60

- `h60_mfd` gets the display class and, on each of the four screens, one textured rectangle shown when that screen's page number is the PFD.
- A feed function sends the value slots, the text slots and the engine values the vector page read directly (heading, pitch, bank, vertical speed, waypoint distance). It runs only on a client crewing an H-60, on the 30 per second clock.
- The old vector PFD stays in place behind a switch (§9 R5) so testers can compare the two in the same flight.
- Two CI checks in `tools/validate_tree.py`: the committed page matches what the build script produces, and every slot the page reads is claimed in the ledger.
- Changelog fragment.

**Done when:** the web PFD flies on all four screens in a local build, and both checks run in CI.

### WP5: test wave and cutover

- Dev build with a test card: every PFD format against the old page, two pilots in multiplayer on different pages, FLIR open at the same time, frame rate, a mission restart, respawn, switching aircraft, and Zeus or spectator.
- When Riverman signs it off: delete the vector PFD files and the switch in a follow-up PR.

### WP6: the next pages (outline only)

Each page repeats WP2 to WP5. Proposed order:

1. EICAS: bars and text; the caution boxes stop needing baked art.
2. ND.
3. TAC: needs a probe first for the moving map (a picture or map control behind the browser).
4. FLIR: the camera picture behind the browser is already proven.
5. JVMF and IVHMS: text pages; need a text list element.
6. The standby instrument, clock and flight director panel.

Outside this plan: the FMS (rides Perk's revamp), the HMD (its own decision), and the Pong game (its fate is an open 5.5 item).

## 6. Branch and PR strategy

Sequential small PRs, each cut from Main:

1. `chore/required-version-2-20` (WP0; the spike branch itself is never merged).
2. Shared kit PRs in the shared repository and the H-1 repository (WP1, WP3).
3. `feature/web-display-pfd` (WP2 and WP4 together: profile, page, wiring, checks).
4. `cleanup/remove-vector-pfd` (WP5).

This plan and the proof notes are docs and go to Main directly.

## 7. Verification and acceptance

- **Picture comparison:** the renderer's output against the Studio's drawing for a fixed list of states, run after every renderer change, for both aircraft.
- **Config dump:** the in-game dump against Main shows only the expected changes on the four screen classes.
- **Reference set:** the web PFD beside the WP0 screenshots and the TM figures, state by state.
- **In game:** the WP5 test card, flown by Riverman before any PR is opened.
- **CI:** zero HEMTT warnings as today, plus the two new checks.

## 8. Do-NOT list and risks

**Do not:**

- Edit the generated page by hand. Change the design or the renderer and rebuild.
- Copy the renderer into this repository as a separate version. A fix goes to the shared kit.
- Change what a slot means, or touch the scripts in `h60_helisim` that fill them.
- Feed the page every frame.
- Convert a second page before the PFD has passed WP5.
- Plan anything for the MLASS.

| Risk | What we do about it |
|---|---|
| Frame cost with the FLIR picture-in-picture open | Measured in WP0 before any design work |
| The moving map may not work behind a browser | Probe before the TAC page; the PFD does not depend on it |
| The browser's display closes with the mission display (restart, respawn) | The feed function recreates it; on the WP5 test card |
| The H-60 now waits on a shared kit release | Pin the kit version the page was built with; the CI check catches a mismatch |
| The Studio copy carries about 60 local patches on top of Xov's original | Keep one patched copy for both aircraft, with the patch list |
| Players on a game version older than 2.20 | State it in the release notes |
| The new aircraft model may change the screen shape | Only the profile's screen shape and corner point names change; the page is redrawn by the build |

## 9. Open items for Riverman

- **R1. Home of the shared kit.** Recommended: the Interaction Framework repository, which both aircraft already require. The renderer, build script and tests go under its tools; the runtime pieces become a new framework addon. The cost is a framework release before the H-60 PFD can ship.
- **R2. Target release.** Recommended: WP0 and WP1 now, the PFD in 0.9 dev builds behind the switch. It does not belong in 0.8.1.
- **R3. Where the Studio project file lives.** Recommended: in this repository, with the traced reference pictures stripped out, so other contributors can edit pages. The H-1 keeps its file outside its repository because the tool can embed manual pictures.
- **R4. Draw to the TM, or copy today's page first.** Recommended: draw to the TM, since everything is redrawn anyway.
- **R5. The old/new switch.** Recommended: under the existing developer mode setting, not a player option.
- **R6. Who draws.** The Studio work needs one owner per page. Riverman, Perk and Xov are the candidates.
