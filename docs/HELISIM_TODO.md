# UH-60 HeliSim integration - to-do

Open items for the H-60 pack (`addons/h60_helisim`) and the HeliSim Core work it depends on.

## HeliSim Core

- [ ] **Merge and publish Core 1.2.0.** Committed on Core branch `release/1.2.0` (not merged to
  master, not pushed): the mass `Equipment` block, control mixing from config, the simple rotor
  `controlMap[]`, casual upright tail rotors, per-engine fuel selectors and "off", a flag per control position (`bmkhs_<control>_<Position>`), `bmkhs_fnc_controlAllowed`, drive
  failures latching on every engine a summing component carries, the rig's force path and the
  guide's outputs Reference. The H-60 depends on all of it.
- [ ] **Fire model.** Core has none (`SYS_ENG_OIL_FIRE_CHANCE` is defined but unused), so the
  H-60's FIRE lamp is never lit.
- [ ] **Battery low-charge threshold.** Core only exposes the 0.25 dropout, so the H-60's BATT
  LOW lamp is never lit.
- [ ] **Transmission failure is two events, not one.** The systems solve fails the transmission
  at 0.85 (`SYS_COMP_DMG_THRESH`), dropping the accessory and tail drives - pumps, generators,
  hydraulics - while `breaksOnFailure` (rotors, engine overspeed) waits for 1.0. Before Core
  (AH-64D #804) it was one moment at 1.0. Applies to every pack.
- [ ] **Core's rigid body feeds every reader** (pinned 2026-12-11). While it has the aircraft, 84
  reads in 34 Core files still take Arma's state - attitude (`BIS_fnc_getPitchBank`, `vectorDir` /
  `vectorUp`), heading (`getDir`, `direction`), position (`getPos`, `getPosASL`), `velocity`, and
  model/world transforms (`vectorWorldToModel`) - and Arma's pose is Core's last write plus one
  Arma step. The BET rotor (`fn_rotorBlade`) calls `addForce` itself, so its forces skip Core's
  rigid body. Needed before fixed-step sub-stepping: Arma's state does not change between sub-steps.

## Possible future Core features

Not planned - candidates, recorded so the reasoning isn't lost.

- [ ] **Rotor downwash on the stabilator.** `wing/fn_wing.sqf` gives the stabilator freestream
  air and rotation only - no rotor wake. Adding the main rotor's induced velocity (momentum
  theory, from thrust, density and disc area) to the stab's relative wind, scaled by a tuned
  wake-impingement curve (wake skew against the stab's position), would give the UH-60's
  low-speed pitch-up as the wake sweeps the tail (~15-40 kt), make the stabilator schedule and
  stab failures matter at low speed, and let the rig derive collective to pitch mixing. Needs
  the wing force path ported to the rig to tune.

## Hatchet framework

Do after the H-60 HeliSim integration is complete.

- [ ] **Merge the per-move lever speed PR** (`Project-Hatchet/hatchet-framework`,
  `improvement/lever-anim-speeds`). Hatchet's `animSpeedCode`; the power levers already use
  it (`fnc_leverSpeed`) and fall back to `animSpeed` until it ships. See `docs/HATCHET.md` → Rates.

## After the H-60 release

- [ ] **Update the EC665 and AH-64D to HeliSim Core 1.2.0.** 1.2.0 adds the mass `Equipment`
  block, control mixing, the rotor `controlMap[]`, casual upright tail rotors and the guide's
  outputs Reference - all optional or no-ops for an aircraft that declares none. Re-vendor Core's
  headers in each, raise their stated minimum Core version, and check each still builds and
  flies (the AH-64D's tail is already upright, so casual is unchanged for it).
- [ ] **Rework the AH-64D and EC665 pedals the H-60's way.** Give each tail rotor a
  `controlMap[]` and a three-row (left / mid / right) lift and drag table, fitted with the rig
  (`python/dev/forces.py`, pointed at the pack with `BMKHS_CONFIG`): hover trim where the pilot
  should hold it, full pedal holding full collective, equal spare yaw both ways. Then
  flight-test the yaw rate. Both still use the old multi-row pedal tables.
- [ ] **One gate function for every gate reader.** Core checks `gate[]` (a variable name, or
  `{circuit, threshold}`; all must hold) inline in each reader: producer, converter, storage,
  systems debug, `controlAllowed`, engine governor, gas turbine starter, control mixing and the
  FMC. Replace every copy with one Core function. Same behaviour; the producer and
  `controlAllowed` keep recording which gate failed (`GateWhy`) around it.

## H-60

- [ ] **Oil pressure on the EICAS.** Find its spot and color it: 22-26 psi idle, 26-100 psi
  normal, 100-120 psi 5 min limit. `oilPsiLimits` is `{0.22, 1.20}`; Core has no timed oil band.
- [ ] **Tune the flight director.** It is Core's now (`FMC >> FlightDirector`, `uh60_fd`
  deleted); its gains in `helisim_flightControls.hpp` are a first cut. Fly each mode - RALT,
  ALT, ALTP capture, IAS, HDG (by bank above 20 kt, by pedal below), FMS and HVR - and tune.
- [x] **Ground handling outside HeliSim.** HeliSim owns it: Core's wheels carry the aircraft and
  Core's rigid body moves it on them (Core 1.6.0.0). `fnc_taxiTick` and `fnc_pbHoldTick` are gone.
- [ ] **MH-60S seats.** Its classes were not in the seat measurement, so they count pilots
  only.
- [ ] **Finish tuning the control mixing.** All mixes come from the rig
  (`python/dev/forces.py`) at 80% of full compensation, against the REALISTIC centre of mass
  {0, 1.605, 0.3} at 7671 kg: collective to yaw / roll / pitch, yaw to pitch, yaw to roll.
  Still open: CollectiveAirspeedToYaw (No.2 FCC) is 0 - not derived. Re-run the rig whenever the
  rotor tables or the centre of mass change.
- [ ] **Something opposes yaw in game.** A 100 kN.m yaw torque test (pedals centred, FMC on)
  reached 41 deg/s in 0.22 s, then collapsed to ~4 deg/s within a second with the torque still
  on, and swung back the other way when it was removed - a building, stateful counter-moment
  well over 100 kN.m that no logged Core output accounts for. It is why the tail rotor needs
  several times a real 60's thrust (and the roll and right-pedal sink that come with it).
  Next step: the same `[YAWDAMP]` test in the AH-64D, to tell a common cause from an H-60 one.
- [ ] **Pedal turns while taxiing.** On the ground Core's rigid body is off and Arma's physics turns
  the aircraft, and its damping holds the yaw: the rate sits flat as the speed changes (3.3-3.6 deg/s
  from 3.2 to 6.3 kt on right pedal), which a tire would not do. Full keyboard pedal at taxi collective:

  | Wheels (`H60_base.hpp`) | Right: net yaw moment, rate | Left: net yaw moment, rate |
  |---|---|---|
  | As Main had them (flown 2026-12-10) | -34.4 kN.m, 1.2 deg/s | +5.6 kN.m, none |
  | Tail wheel `frictionVsSlipGraph` 0.1, a free castor (flown 2026-12-11) | -30.9 kN.m, 2.6 deg/s | +10.9 kN.m, none |
  | And the mains' `latStiffY` 18 to 4 (flown 2026-12-11) | -35.3 kN.m, 3.4 deg/s | +13.9 kN.m, -1.4 deg/s |

  Left is also short of moment: the mixing unit's collective to yaw puts the tail rotor at 0.70-0.81
  of its right travel at taxi collective. Built, to fly: Arma's wheels are gone from
  `H60_base.hpp`. Core's wheels carry the aircraft and Core's rigid body has it on the ground as in
  flight, the struts and grip forces of the frame; Arma has it only while it is held on its wheels
  and for 1 s after a collision. `helisim_wheels.hpp` declares the mains braked and the tail wheel
  castoring, locked by `tailWheelLock` (locked at rest); `castorTrail` 0.09 m, `muCastorLocked` 0.8
  and `castorPinAngle` 5 deg are the AH-64D's, unsourced for the UH-60.
  Not known until flown: whether the model's land contacts touching the ground fire
  `EpeContactStart`, which would hand the aircraft to Arma every frame.
- [ ] **Lift-off with the parking brake set.** Flown 2026-12-10: sitting 3.9 deg left side low, the
  collective 0 to 0.5 in 0.6 s, cyclic centred - with 87% of the weight off it rolled left at up to
  31 deg/s to -31 deg, drifting left 2.4 m/s, and settled back on the gear at -24 deg. The brake was
  set (lever at 286.01 s, the lift at 288.07 s). Not yet separated: the 2022 SFM brake blocks the
  handle lowers (`addons/uh60/model.cfg` `wheelbrakes_down`), the wheels' `maxHandBrakeTorque`, or
  the slope and the fast collective. Arma's wheels, and their `maxHandBrakeTorque`, are gone with
  Core's wheels: fly it again.
- [ ] **Gear animation angles.** The struts (`damper_*` in `addons/uh60/model.cfg`) read Core's
  stroke, 0 fully extended to 1 at static; their angles are Arma's old damper travel over the same
  stroke (0.51 rad mains, 0.27 rad tail), not checked. The tail wheel's swivel
  (`wheel_rear_castor`, Core's `tailWheelCastor` in degrees) has its sign unchecked. Set both by eye.
- [ ] **Rolling wheels.** The wheels do not turn: their spin read Arma's wheels, gone with Core's
  wheels, and Core has no roll source. The `Wheel_*_source` sources and the `wheel_l`, `wheel_r` and
  `wheel_rear` animations were deleted with them (2026-12-11); a Core roll source per wheel, from
  the distance rolled, brings them back.