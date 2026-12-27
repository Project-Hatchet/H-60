**0.8.1**

 - Fix the UH-60 pitching nose down as it lifts off: the control mixing now holds the nose level against the canted tail rotor, so a centered stick holds the hover
 - UH-60: centered pedals hold the hover at 18,250 lb, in place of about a third left pedal
 - UH-60: the stick is calmer than before, roll most of all, and the pedals answer about the same at every airspeed
 - UH-60: a held pedal key turns the nose at the same rate either way in the hover
 - UH-60: auto pedal swings the nose less in a quick stop
 - UH-60: the squat switch is on the left main wheel, so the controls take over as the main wheels lift instead of waiting for the tail wheel
 - MH-60M, MH-60M DAP and HH-60: a freshly spawned aircraft starts with full main tanks and an empty ERFS tank, about 1,340 lb lighter than before. Refuel to fill the ERFS
 - Fix the main tanks losing or gaining fuel when the ERFS tank is fitted or removed: a tank is fitted empty, and removing one takes only its own fuel

**0.8.0**

 - Requires HeliSim Core 1.6.0.0. Keyboard and mouse now fly the cyclic and pedals through HeliSim's rate command: a key or the mouse asks for a rate, and the aircraft holds its attitude on release
 - Ground taxi is HeliSim's: the Simple Flight Model taxi drive is removed, and keyboard and mouse pilots get HeliSim's auto taxi (forward key holds 6 kt, back key 6 kt backward, released brings the aircraft to a stop; taking off, the forward key brings the nose to 1.5 deg nose down once the tail is up, held to lift-off) and auto pedal on the wheels: a held pedal asks one steady 20 deg/s turn, no tap, blending into the air's rate by 50 ft when held through lift-off, as the forward key does in a rolling takeoff, and a released turn stops and holds its heading, held where it is if it has not stopped within 2 s. The tires now resist a turn, so the wheels help stop it
 - The parking brake lever and HeliSim's own parking brake are now one control, so the lever, the advisory and the brake always agree. Its keybind is HeliSim's "Parking Brake - Release/Set", in the HeliSim Flight Controls group, from either pilot seat; the H-60 Cockpit "Parking Brake" bind is gone, so rebind it
 - Torque in forward flight now follows gross weight and air density: a heavier aircraft, or the same aircraft in thin air, takes more torque at speed. Sea level, 15 C at 18,000 lb is unchanged
 - MFD velocity readouts no longer flicker - they read HeliSim's smoothed velocities
 - Ground taxi on the rotor: the aircraft now rolls, stops, brakes and runs down a slope on its wheels from the rotor's push, where before it would not move until the rotor lifted nearly all its weight. The parking brake holds it through HeliSim, which replaces the old slope hold
 - Slower at altitude: at max range torque the aircraft now loses speed with height, about 140 kt at sea level, 136 kt at 4,000 ft and 130 kt at 8,000 ft on a 20 C day (it held 132 kt at 8,000 ft before). The altitude drag is scaled from the AH-64D's until it is fitted to the UH-60's own chart
 - Airframe aerodynamics corrected: the stabilator and tail fin dragged the aircraft forward, and the fuselage side pushed it further into a sideslip; both now oppose the airflow. The fuselage's lift and side force now follow published wind tunnel data (Padfield), in line with the UH-60's own, where before the fuselage lifted backwards. The main rotor is refitted to the same power curve
 - Flies on HeliSim's own rigid body. The nose is no longer pulled onto the direction of flight: with the ball centered the aircraft carries the sideslip the real one does (about 21 deg at 40 kt, 2.5 deg at 70 kt, within a degree of zero from 90 kt up), and the pedals work the trim ball as they do in the aircraft
 - Refitted as a whole to UH-60A flight test data at 18,000 lb: pedal position by airspeed, pitch attitude and stick position from 70 to 120 kt, 2.4 deg left side low in the hover, on the same power curve. Full cyclic gives about 120 deg/s of pitch and roll in the hover. The pedals have about a sixth of the yaw power they had, with the yaw SAS, heading hold, turn coordination and auto pedal resized to it
 - The stabilator now sits in the rotor's downwash, as its schedule expects, instead of lifting the tail at low and medium speed: the aircraft no longer trims nose low with the stick aft between 60 and 100 kt. Stable in pitch and yaw with the SAS off from 40 to 140 kt
 - Altitude hold holds through a turn: more vertical speed damping and a working integral, the same change that fixed it on the AH-64D
 - The attitude hold is a pure attitude hold at every speed: the airspeed hold above 50 kt is removed
 - The flight controls are mixed as the UH-60's mixing unit mixes them, at its published gains: forward and left cyclic come in with collective, and tail rotor pitch comes in with collective. Aft cyclic comes in with left pedal at a fifth of the published gain - at full gain auto pedal's stroke through 50 kt pitched the nose up past the attitude hold. The pedals have the aircraft's travel and move the tail rotor between its real pitch stops (flown 2026-12-10)
 - Refitted with the mixing at 18,000 lb, the nose drag set so the aircraft flies its 3 deg mast tilt nose low at max range, 129 kt: torque within 0.4 percentage points of the power curve from the hover to 140 kt, the pedal on the flight test positions at every speed, full cyclic a mean of about 120 deg/s of pitch and roll in the hover. From 70 to 120 kt the nose sits 0.8 to 2.1 deg lower and the stick 0.10 to 0.15 of its throw further aft than the flight test's. The altitude drag rises from the new sea level drag as before, scaled from the AH-64D's until it is fitted to the UH-60's own chart (flown 2026-12-10)
 - The yaw SAS, heading hold, turn coordination, rate command and auto pedal resized to the new pedal power, about 10% more gain; the roll loops about 7% less and the pitch loops 1.5% more (flown 2026-12-10)
 - The wheels are HeliSim's: a strut and tire grip on each, the mains braked and the tail wheel castoring, and HeliSim's own rigid body moves the aircraft on the ground as it does in flight. The pedals turn the aircraft on the ground, where before Arma's physics damped the turn to a few degrees a second. The struts and the tail wheel's swivel animate from HeliSim. Known issue: the wheels do not turn as they roll
 - Tail wheel lock: HeliSim's "Tail Wheel - Unlock/Lock" keybind, from either pilot seat. It is locked at spawn; locked, the tail wheel pins once it swings back near center. Its locked friction and pin angle are the AH-64D's until the UH-60's are sourced
 - The model's wheels and HeliSim's now match, in flight and at rest: the struts animate on the UH-60's own strut angles, and HeliSim's axles are swung to them. Before, the drawn wheels sat 13 to 20 cm below HeliSim's and went into the ground. The tail wheel's swivel now turns the right way, and the wheels are gone from the model's geometry LOD (flown 2026-12-12)
 - Fix the HUD help text not showing your Help and Interaction keys, and drop its line for the Flight Director standby key that no longer exists
 - Fix vehicle-in-vehicle loading: finishing a load after leaving loading mode could unload the carrier instead, and every load attempt wrote script errors to the game log
 - Fix Stabilize Hook securing (stowing) the hook instead when pressed by a crew member who does not own the aircraft
 - Fix the hoist winch keys doing nothing for the crew when the aircraft belongs to the server (AI pilot)
 - Fix FLIR track waypoints created from the FMS completing on their own, and the MFD waypoint button failing for map marks and microDAGR waypoints
 - Fix the caution/advisory list sometimes skipping an entry when clearing, and parking brake, backup pump and JVMF advisories writing errors to the game log every second
 - Fix cTab markers of an unknown type importing into JVMF without a label
 - The TAC map cursor now syncs to the rest of the crew at most ten times a second while you slew it, instead of every frame
 - Fix script errors in the game log from the ACRE comm pages and knobs before the radios are ready, the FLIR in gunner view with no FLIR page open, an empty JVMF inbox, the hoist hook repair check, and every module start-up (CAS, FMS, MFD, JVMF, ground)
 - Fix diagonal streaks across the MFDs (TAC map, FLIR and every other page) that turned with your view - the screen glass was mirroring a photo of a grass field
 - The FLIR and sling-camera picture on the MFDs now keeps its proportions on any monitor - it was squeezed sideways, badly on ultrawide (21:9, 32:9) screens
 - Fix the FLIR lock grabbing a vehicle far off that you were not looking at (behind a hill, a building or past your aim point). A narrowly missed target is still caught, but only one in front of what you are aiming at, close to the aim line, inside a window that narrows as you zoom, and in line of sight; aircraft against open sky can now be locked the same way
 - Fix one press of the FLIR lock key sometimes locking and releasing at once
 - Fix the copilot's fullscreen FLIR always opening in daylight TV even with a thermal or NVG mode selected, green-hot never applying in fullscreen, and the MFD FLIR picture coming back in the wrong mode after Zeus or spectator
 - Fix getting out (or respawning) while in the fullscreen FLIR leaving its camera or key hooks behind, and the sling camera continuing to render after you leave the aircraft
 - Rename the pack's identifiers from vtx to hct (Hatchet): classnames (e.g. hct_UH60M, hct_MH60M_DAP), functions, CBA settings, keybinds and addon (CfgPatches) names. Missions made with older versions keep working: the old vtx_* aircraft, crew, stretcher, magazine and addon names still load (as hidden aliases), and the old function names still work. **Your H-60 CBA settings and keybinds reset to defaults once** - set them again in Options > Addon Options / Controls
 - The sound addon now builds as hct_h60_sounds.pbo
 - The editor, Zeus and Addon Options categories are now named "Hatchet H-60" instead of "VTX". Every player-facing name, tooltip and hint now comes from the stringtables, so the pack can be translated
 - Fix a damaged MFD's flicker sometimes leaving the screen stuck on the wrong page, or undoing a page the crew had just selected
 - Fix the hoist hook, IR laser and cockpit switch keybinds triggering while you are not in an H-60 (#664)
 - Fix both pilots slewing the FLIR at the same time: whoever opens the fullscreen FLIR first has control, and the other pilot can still open it and watch
 - The last two H-60 keybinds moved from Controls > Configure Addons to the game's own controls menu, where every other H-60 keybind already is: "Help Mode" (Controls > H-60 Interface, default Ctrl+H) and "FLIR Copilot Camera" (Controls > H-60 FLIR, no default). **Bind them again** - bindings made under Configure Addons do not carry over
 - Developer panel matches HeliSim Core 1.6: the removed Realism, Mouse Joystick, Auto Pitch and Auto Roll lines are gone, Sticky Yaw reads its new setting, Auto Taxi is shown, and the Environment line names all nine presets
 - Add the APU ACCUM LOW advisory: shown from the APU accumulator dropping below 2600 psi until it is full again, together with the ACC LOW lamp, so it goes out as the backup pump stops
 - The backup hydraulic pump is now modelled: it needs AC power, recharges the APU accumulator in about 90 seconds after an APU start and stops once it is full, and comes on when a main hydraulic pump loses pressure
 - The backup pump advisory now reads BACK UP PUMP ON as in the manual, follows the pump itself, and shows for every crew member
 - The APU accumulator no longer refills from the rotor turning; it needs the backup pump, so a second APU start needs AC power first (APU generator or main generators)
 - An APU start now needs 2400 psi in the accumulator (was 2600), so it can work with APU ACCUM LOW still showing
 - An APU start without enough accumulator pressure now spends what pressure there was, fails, and shows the APU FAIL caution and lamp until APU CONT is switched off
 - Add the Hand Pump APU Accumulator ACE interaction on the aircraft: offered while the accumulator is low (until it is full again) and the aircraft has no electrical power at all (battery off), needs no tools, and takes 90 seconds from empty to full (about 50 seconds to reach enough for a start); stopping early keeps the pressure pumped so far
 - Add the PRIME BST PUMP ON advisory: shown while the FUEL PUMP switch is at APU BOOST or an engine starter is turning
 - HYD PUMP 1 FAIL and HYD PUMP 2 FAIL now show whenever a pump is below 2000 psi, including on APU power with the rotor stopped
 - The No. 2 pump caution now reads HYD PUMP 2 FAIL
 - Add the PRI SERVO 1 FAIL and PRI SERVO 2 FAIL cautions: shown while that hydraulic stage is below 2000 psi and the backup pump is not feeding it
 - T/R SERVO 1 FAIL now follows the same rule, so it also shows on APU power with the rotor stopped, and clears while the backup pump runs
 - The servo cautions sit on their own side of the EICAS: PRI SERVO 1 FAIL and T/R SERVO 1 FAIL on the left, PRI SERVO 2 FAIL on the right
 - ROTOR BRAKE ON is now an advisory, as in the manual, instead of a caution
 - Remove the HULL INTEGRITY CRIT, LEFT STN HANG and RIGHT STN HANG cautions; a hung station still shows its red cross on the FLIR weapons page
 - The EICAS cautions and advisories are now drawn in the manual's seven boxes: upper left and right (3 lines), middle left and right (6), lower centre (2), lower left for the advisories and lower right for the overflow (6 each); the two lower boxes always show their border
 - Cautions no longer have a fixed line each: every box lists its active cautions from the top, newest first, with no gaps
 - Each caution has a box: generators and hydraulic pumps upper left and right by side, engine 1, PRI SERVO 1 FAIL and the tail rotor cautions middle left, engine 2, PRI SERVO 2 FAIL, the main transmission cautions and APU FAIL middle right, FUEL 1 LOW and FUEL 2 LOW lower centre, STBY INST NOT ARMD, STAB MANUAL MODE and CMWS FAIL lower right
 - When a box is full its oldest cautions move to the lower right box
 - The advisories moved from their old list into the lower left box, newest first
 - The two lower boxes have pages of six lines: with more than one page a box shows its paging arrows and PAGE n OF N, and the two bezel keys beside it (L5/L6 for the advisories, R5/R6 for the cautions) turn the page; the PAGE label beside the advisory box no longer shows all the time
 - MASTER CAUTION now acknowledges only cautions that have been showing for two seconds, as in the manual; a newer one stays black on yellow with the capsules lit until the next press
 - The EICAS TEST key fills every caution and advisory box while held
 - MAIN XMSN PRES now reads MAIN XMSN PRESS and the PARKING BRAKE advisory reads PARKING BRAKE ON, as in the manual
 - STAB FAIL is now STAB MANUAL MODE, as in the manual; lighter stabilator damage shows the new STAB DEGRADED advisory first
 - Remove the FLIR FAIL, MFD BUS ERR and EGI FAIL cautions, which the aircraft does not have; a damaged FLIR or MFD still shows on the display itself
 - Fixed the EICAS cautions showing only for whoever owns the aircraft (usually the pilot): every crew member's displays now show the same cautions, acknowledged or not, and the ND / TAC caution pop-up follows them
 - MASTER CAUTION acknowledges for the whole crew, from either pilot's capsule
 - An acknowledged caution stays acknowledged when another pilot takes the aircraft over, or when the pilot gets out and back in
 - Fixed the T/R SERVO 2 ON and STAB DEGRADED advisories, the CMWS and FLIR failure indications and the hung station crosses on the weapons page showing only for the aircraft's owner
 - The EICAS TEST key now only fills the boxes of the crew member who holds it, and no longer brings every caution back as new for the crew when released
 - The CAS window on the ND and TAC pages now lists exactly what the EICAS boxes hold: cautions at the top, then advisories, newest first in each, so the message that opened the window is always in view
 - Fixed a burst of script errors when a crew member's displays start in multiplayer, which could leave the EICAS caution boxes and the CAS window empty until the next caution changed
 - The MH-60M variants now use the same helmet display as every other H-60, the HUD-24T layout, with their extras on top: the waypoint home plate and name, the FLIR line-of-sight triangle (with laser ticks) and the weapon aiming marks with the weapon's name and rounds
 - The MH-60M's old helmet display is retired, and with it the DVE hover page, the airport corner markers and the two decluttered modes
 - The FLIR triangle on the MH-60M display now shows only once the FLIR is deployed
 - The HMD Default Mode setting is now Off, Imperial or Metric and works on every variant: it never applied to the UH-60M, S-70i or HH-60, which always started with the display off. **A default of "Imperial Decluttered" or "Metric Decluttered" needs setting again**
 - The FMS has one HUD page for every variant (OFF, IMPERIAL, METRIC, BRT, DIM)
 - The M230 has new sounds from the AH-64D: refreshed firing sounds, plus fly-by, sonic crack and impact explosion sounds for its 30 mm rounds
 - The Hellfire has new sounds from the AH-64D: launch sounds at every distance, an in-flight sound, and its own explosion with debris and echo
 - The rocket pod has new sounds from the AH-64D: launch sounds at every distance for the Hydra and APKWS, and an in-flight sound, fly-by and explosion for the APKWS
 - The rocket weapon is now named M261, after its pod; M299 is the Hellfire launcher
 - Fix Ripple firing only one rocket when using the Fire Selected Weapon key: holding the key now keeps firing, as it does with the guns
 - Fix the HMD weapon name reading "DAR" after the Fire APKWS, Fire Rockets, Fire Missile or laser designator key was used with the M299 rockets selected; the selected fire mode (Single or Ripple) is now kept
 - Add Hydra 70 rocket pods by warhead: M151 high explosive, M282 high explosive incendiary and M278 infrared illumination, alongside the M229; pick them in the loadout menu
 - The Hydra rockets are now our own, from the AH-64D: its rocket models, motor smoke, flight behaviour and sounds; the M229 no longer fires the game stock rocket
 - The rocket pylon picture on the weapons page shows the rocket type: 6PD for the M151, 6RC for the M229, 6MP for the M282, 6IR for the M278
 - Add the Hydra 70 M255A1 flechette pod, from the AH-64D: the rocket bursts 400 m short of its target and throws 1,179 steel darts forward in a narrow cone; a puff of red smoke marks the burst
 - The flechette rocket is set for the ground along its line of fire, so aim the aircraft at the target. It can be set from 800 m to 7.5 km
 - Add the Hydra 70 M264 smoke pod: the rocket bursts 100 m short of the ground along its line of fire and drops canisters that lay a white smoke screen for about two minutes
 - Add the Check Accumulator Pressure ACE interaction: shows the APU accumulator pressure, from outside the aircraft or from any cabin seat
 - The Hand Pump APU Accumulator interaction moved into the cabin, where the pump is: it is now a self interaction from any cabin seat (not the pilot seats), and stops if you leave the aircraft
 - Pedals: centered pedals hold the nose straight on the ground with the collective down, the hover takes about a third left pedal, neutral is at 90 kt, and more speed takes progressively more left pedal
 - Pulling collective now needs some left pedal: the automatic collective-to-pedal mixing is cut in half
 - Auto pedal: a held pedal key turns the nose at the same rate left and right in the hover
 - Door minigun firing arcs now match the real mount limits: 1.5 degrees up and 55 down; 81 degrees aft of straight out on both guns; the left gun traverses 90 degrees forward (to dead ahead), the right gun 78. Previously both guns reached 70 down and about 80 forward / 75 aft (MH-60S pylon variants keep their own arcs)
 - Retire the MH-60M DAP MLASS variant. It no longer appears in the editor, Zeus or the Virtual Garage. Missions that already placed one keep working: the old classname now spawns a regular MH-60M DAP. Saved MLASS pylon loadouts are ignored (the game log may show harmless unknown-magazine warnings)
 - Fix the cabin, kneeling, DAP passenger, S-70i and MH-60S GAU-21 cabin seat firing arcs never applying - the limits were written in a form the game read as text, so those seats had no arc limits at all
 - Automatic Engine Startup rebuilt for HeliSim and moved behind a new Developer Mode setting (Hatchet H-60 > Developer). Developer Mode also shows a panel with live HeliSim state whenever you are in an H-60 and turns on script debug messages. The start now waits on the APU, bleed air, engine and generator state instead of fixed delays and is not a supported way to start the aircraft. Replaces the Simple Startup and Enable Debug Messages settings
 - Add the hoist operator role: the right crew chief gets a "Enter Hoist Operator" ACE self-interaction (same menu as the DAP Turn Out) (right cabin door open, hoist fitted) that moves them onto the "Door Right 1 (hoist controls)" seat and makes them the aircraft's hoist operator; "Exit Hoist Operator" moves them back. Their crew seat stays reserved while they are on the hoist (on armed aircraft the right minigun is unmanned and locked during hoisting). Pilots keep hoist control as before
 - Passengers who sit in the "(hoist controls)" seat no longer get hoist control - only the designated operator does (deliberate tightening of the 0.7.9 behavior)
 - Works on every aircraft with the pendant seat, including the S-70i (Right Crew Chief) and MEDEVAC (Right Window)
 - DAP: the right crew chief can run the hoist while turned out (the turned-out spot is the hoist station on the DAP)
 - MEDEVAC window seats and S-70i crew chief seats now start turned in - you no longer board already leaning out of the window (turn out as usual when you want to)
 - Fix attaching a removed part (rescue hoist, fuel probe, cockpit doors, ERFS tank) doing nothing while you are still carrying it

**0.7.10**

 - Dev 0.7.10.91/.92: MFOS crew chief seats rebuilt at a quarter of the detail in every LOD; minigun safety cover and switch animate for the door gunner; seats visible through the windows from outside (glass draw order) #626
 - Dev 0.7.10.82: DAP crew chief Turn Out rebuilt as an owner handshake so it works in multiplayer #626

**0.7.9**

 - Add Fire Laser [HOLD] and IZLID [HOLD] keybinds - active while held, off on release #580 #581 #584
 - Block autohover and countermeasure keybinds from the cabin and rear crew seats #557 #589
 - Fix the pilot's fullscreen FLIR not refreshing its overlay readouts (like the GEOLOCK indicator) #592

**0.7.9.1**

 - Fix the rescue hoist in multiplayer - the hook and anyone riding it now lower away from the aircraft instead of staying stuck at the cabin #576
 - Fix engine and APU start/shutdown sounds not being heard by other players nearby #578
 - Make sound playback work on servers with strict remoteExec whitelists #578
 - Fix engine systems getting confused when more than one aircraft is running #577
 - Fix the IZLID IR laser beam drawing from the wrong position - pilot and copilot each get their own correct beam #579
 - Fix the FLIR weapons page flooding the game log with errors on aircraft with missing or 4-pylon weapon stations #566
 - Fix an error when paging through an empty FMS page list #573
 - Fix the flight director ALT increase/decrease keybinds #561
 - Fix the Rescue Hoist scroll menu showing the wrong name #563
 - Fix script errors left behind by previously removed functions #569 #562
 - Fix several config typos that had in-game effects #572
 - Fix the internal numbering of the helicopter's texture slots so retextures apply to the right parts #565
 - Remove leftover debug text printed to players during rotor fold and in the FLIR and engine code #571 #564
 - Smaller download - developer-only scripts and raw texture source files are no longer packed into the mod #570

**0.7.8.1**

 - Fix copilot cockpit interior not rendering (missing upper console, no get-in animation). Copilot turret optics are temporarily removed - the seat renders correctly again; optics return once the model gains a View - Gunner LOD #556
 - Fix FLIR vehicle lock/tracking for both pilots in PiP and both fullscreen views: lock key now works in every view, locking targets the object the camera ray hits (with a boresight cone fallback for movers), and the cameras actively follow the tracked vehicle #538
 - Fix FD IAS keybind
 - Add condition for ACE actions when cabin doors are blocked by units or FRIES
 
 **0.7.7.3**

 - New editor preview images for MH models
 - Add "Stabilize Hook" Modded Keybind
 - Remove Redundant Hoist CBA Keybinds
 - Remove Redundant MFD CBA Keybinds
 - Remove Redundant FLIR Slew CBA Keybinds
 - Remove Flight Director CBA Keybinds
 - Remove Deprecated Debug Settings

**0.7.7.2**

 - Increase head move range
 - Add MH-60M and DAPs to Air Control buy list

**0.7.7.1**

 - Fix hook deployable when hoist is hidden
 - Fix non-DAP models able to use IZLID
 - Change IZLID keybind text
 - Fix no textures on HH60G radar and FLIR, Close #551

**0.7.6.9**

 - Fix JVMF not displaying messages on leftmost MFD
 - Fix RPT Cannot create entity with abstract type vtx_pylon
 - Fix jvmf empty message check BCE/cTab
 - Fix hoist hook and helper vehicles having inventory and driver seat
 
**0.7.6.8**

 - Add ace actions for viv to ThingX class
 - Change ESSS retextureable
 - Fix MITAS in viewPilot
 - Fix markings in lod
 - Fix ammo refill on pylon handover
 - Fix RPT "Trying to call RemoteExec(Call) with 0 targets for func"
 - Add setting Use Scripted Camera. If disabled, copilot uses turret optics. Desired behaviour is same as pilot camera.

**0.7.6.7**

 - Fix FMS copilot for non-MLASS models
 - Fix Arma keybinds for IAS and HDG knobs

**0.7.6.6**

 - Add IR laser for pilots and doorgunners, keybind under H-60 Weapons

**0.7.6.4**

 - Fix pilot keybind issues by restoring 0.7.5.2, pilot does not access scripted camera
 - Fix reassignment for outboard pylons
 - Fix unreliability in reassigning pylons
 - Added Copilot can use map in fullscreen FLIR

**0.7.6.3**

 - Sound Improvements by @Aaren PR #532
 - Increase the volume factor for distant sounds
 - Adjust engine sound profiles
 - New volume curve for distant sounds to better manage audio levels

**0.7.6.2**

 - Fix LASS default textures
 - Fix FLIR snapping to initial geolock point when turning off geolock
 - Change normal N key to work while in fullscreen, but not in cockpit where it affects pilot personal NODs
 - Fix keybinds in fullscreen for pilot (zoom, fire)

**0.7.6.1**

 - Can turn off wipers
 - More retextureable areas
 - Fix rotor shaft not visible https://github.com/Project-Hatchet/H-60/issues/527

**0.7.5.6**

 - Add wipers and knob animation

**0.7.5.5**

 - Removed Roadway LOD to roof and cabin deck

**0.7.5.4**
 
 - Fix visual glitch when smoke is behind blurred rotors
 - Fix scripted camera crosshairs persisting
 - Improve distance LODs
 - Add Roadway LOD to roof and cabin deck
 - Add ACE action for fold and unfold with progress bar
 - Add keybinds for adjusting Flight Director modes
 
**0.7.5.3**

 - Fix Stabilize Turret keybind needing T+Ctrl instead of responding to Ctrl+T
 - Improve JVMF use CBA events instead of remoteExec
 - Fix stuck master caution https://github.com/Project-Hatchet/H-60/issues/440
 - Fix pilot unable to access fullscreen FLIR https://github.com/Project-Hatchet/H-60/issues/497
 - Fix various RPT spam https://github.com/Project-Hatchet/H-60/issues/506
 - Fix seam in MH exterior
 