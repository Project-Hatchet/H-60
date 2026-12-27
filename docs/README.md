# H-60 documentation

| Path | What it is |
|---|---|
| `ARCHITECTURE.md` | **The pack's layout:** common base + one PBO per airframe family, the layering rules `tools/validate_tree.py` enforces, variant traits, how to add a variant, how to verify a change. |
| `IMPROVEMENT_PLAN.md` | The master plan: what the AH-64D and MH-47G reference projects teach, phases 0–6 (correctness fixes → base-class consolidation → deletions → HEMTT/CI → conventions → systems architecture → process), the cross-check against the public issue tracker, and sequencing/risk. Start here. |
| `H60_Improvement_Plan_Plain_English.pdf` | The master plan in plain English. |
| `phase-0/` | Correctness fixes. Phase 0 ships as one `fix/<slug>` branch and PR per bug, so the technical detail and verification live in the PR descriptions; the folder holds the plain-English summary PDF. |
| `phase-1/` | Base-class consolidation (**complete**, Stable 0.7.10): `PHASE_1_PLAN.md` (work packages, branch & PR strategy, do-NOT list, open items) and its rendered PDF reader copy. |
| `phase-2/` | Delete first (**complete**): `PHASE_2_PLAN.md`, the as-built record — re-audit numbers, the four PRs and their proofs, deferred items, the byte-identical verification method — and `H60_Phase_2_Plain_English.pdf`, the non-technical summary. |
| `phase-3/` | Build system (**delivered**: HEMTT builds the pack, CI, devbuild and Stable releases run on it, SCons is retired): `PHASE_3_PLAN.md` — the HEMTT migration as staged work packages with their status, the PBO-naming table, rulings; `proof/` holds the equivalence and scouting reports. |
| `phase-4/` | Convention unification (**structural work complete**, 2026-12-12): `PHASE_4_PLAN.md` - what the H-60 overhaul (#668) already delivered, and the work packages that closed the rest: CI holding zero warnings, a small tidy, a CI check on every HeliSim Core name the pack reads, and the cockpit moved into `h60_hatchet`. One optional item is open: `remoteExec` to CBA events. `proof/` holds the baseline and the in-game proof of the cockpit move. Not tied to a version. |
| `phase-5/` | Systems architecture (**in progress**, no phase plan yet): `WEB_DISPLAYS_PLAN.md` - proposed rebuild of the MFD pages as browser-drawn pages designed in MFD Studio, sharing one renderer with the Hatchet H-1, starting with the PFD. |
| `RELEASE.md` | How the pack is built (HEMTT), versioned, pushed to the Dev branch and released to Stable, and how a build-system change is proven. |
| `HATCHET.md` | HeliSim controls through Hatchet: the one path a cockpit switch takes from a click or keybind to HeliSim and back (Brad's integration note). |
| `HELISIM_TODO.md` | Open HeliSim items — Core features the H-60 waits on, framework follow-ups, H-60 tuning (flight director, control mixing, ground handling, MH-60S seats). |
| `phase-N/` | One folder per phase as each gets its detailed plan: `PHASE_N_PLAN.md` plus a rendered PDF, and `proof/` with verification reports once the phase is running. |

## Conventions

- File names in `SCREAMING_SNAKE_CASE.md` are the in-repo references; the matching `*.pdf` is the rendered plain-English or reader copy. When one changes, re-render the other.
- Each phase plan follows the same structure: Objective · Target end-state · Work packages (WP0 is always the verification harness) · Branch & PR strategy · Verification & acceptance · Do-NOT list · Risks & mitigations · Open items for Riverman.
- Design authority for systems work (Phase 5) is TM 1-1520-280-10 (UH-60M operator's manual). The TM and its digest are maintained outside the repo — ask Riverman for access.
