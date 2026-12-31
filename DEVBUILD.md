# devbuild

Machine-generated branch: `Main` @ 898f1bf plus every open PR labeled `Ready for Testing`.
In-game version stamp: `0.8.2.18` (stable `Main` is `0.8.1`).
Do not commit to it, review it, or merge it anywhere - it is rebuilt from scratch on every label change.

## In this build

| PR | Title |
|---|---|
| #701 | HMD: Fix GS Readout and Move Unit of Measurements to Addon Option |
| #704 | IVHMS: Add H-60 Config Self-Check |
| #705 | Add Weapon Action Switch, Gun Triggers, and WOW Hold |

## Changes since the last Stable (changelog fragments)

 - Add rocket pod zones to the DAP and MH-60S: each M261 pod can be loaded by zone (A 12, B 4, E 3 rockets) with a different rocket type in each
 - Remove the full 19-round pods from the DAP's and MH-60S's loadout options, as rockets now load by zone; missions or scripts that fit a 19-round pod need changing to the zone pods
 - Replace the DAP's loadout presets with Default (M151), Escort A (M151, flechettes, IR illumination), Escort B (flechettes, M151) and Anti-Tank (AGM-114K), all with the M230 on the left; the DAP now spawns with the Default loadout
 - Each unguided rocket type is now its own weapon, so the crew can choose between the types carried
 - Fire Rockets keybind fires the rocket type selected, or the first type with rounds left when another weapon is selected
 - Show each zone's rocket type and rounds left on the DAP's MFD weapons page and the new FMS ROCKETS page
 - Fix M229, M278, M255A1 and M264 rockets sticking out of the back of the M261 pod
 - Rebuild the FMS weapons page after the MH-60M's CDU: rockets, 30MM, Hellfire, both miniguns and Master Arm, each showing SAFE, ARM or NOT INST
 - Add an FMS page behind each installed weapon with its stores and rounds left, and a key to make that weapon safe
 - Master Arm now starts SAFE for every pilot weapon, for both pilots' triggers and the fire keybinds; switching it on arms everything, and the laser and flares are not affected by it on the trigger
 - Show SAFE or ARM beside the Master Arm key on the DAP's MFD weapon control page
 - Fix a gun that keeps firing for a few seconds when Master Arm is switched off while Fire Selected Weapon is held
 - Fix the weapon names overlapping on the FMS weapons page
 - Rearrange the FMS Mission Systems menu: NVG-HUD (was HUD) and CMWS (was ASE) on the left, EOS (was FLIR) and WEAPONS on the right
 - Remove the FMS radar page, which did nothing
 - Add an HMD Units addon option (Imperial or Metric); the FMS HUD page now only turns the HMD on or off and sets its brightness
 - Change the HMD Default Mode addon option to Off or On; if yours was Metric, set HMD Units to Metric and HMD Default Mode to On
 - Fix the HMD's metric ground speed showing metres per second instead of km/h
 - Fix the HMD's ground speed in knots reading about 5% low
 - Add an EOS CONTROL page to the FMS, opened from Mission Systems on aircraft with a FLIR
 - Add an EOS on / standby key: the FLIR can now be stowed again after it has been deployed
 - Add an FMS SCAN CONTROL page behind EOS CONTROL, with an EOS scan that sweeps side to side from wherever the FLIR is looking, 15 or 30 degrees to each side, at a low or high rate; slewing or locking the FLIR ends it
 - Fix only one MFD changing to the FLIR picture when the FLIR finishes deploying with its page open on several
 - Add an FMS LASER CONTROL page behind EOS CONTROL: the laser's own Master Arm, LRF/D on / off and the last range lased
 - The laser now has its own Master Arm, which starts SAFE and holds every way of firing it for both pilots; the weapons Master Arm no longer affects the laser
 - Add an FMS LASER CODES page behind LASER CONTROL: two designator codes to switch between and the laser spot tracker code, each set to code A, B, C or D
 - Fix a changed designator or spot tracker code applying only for the pilot who changed it, and going back to code A when a pilot got in
 - Add an FMS EOS POINT CONTROL page behind EOS CONTROL: the grid, bearing, distance and elevation of the point the FLIR is looking at
 - Point the FLIR from EOS POINT CONTROL: FPLN holds it on the active waypoint, ACTIVE TGT on your map mark (Shift + left click), and MAN is a pilot steering it
 - Remove the FLIR slew keys from the FMS navigation and stored location pages; EOS POINT CONTROL replaces them
 - Fix the MFD's Slew To Waypoint key and keybind ignoring the map mark, and slewing to the corner of the map with no waypoint
 - Fix the FMS navigation page's grid and SEND key ignoring the map mark
 - Add an FMS CMWS CONTROL page, opened from Mission Systems: chaff and flares left, the dispensers' SAFE / ARM, and AUTO / BYPASS
 - Flares now start SAFE: arm the dispensers on CMWS CONTROL before any seat can release them, and nothing releases on the ground
 - Add AUTO flares: armed and in AUTO, the CMWS releases three rounds from every flare bucket by itself at an incoming heat seeking missile; BYPASS leaves it to the crew
 - Add chaff, released by hand, one cartridge a press, with the new "Release Chaff" keybind by either pilot; it only works against radar guided missiles
 - Change the countermeasure loads: 60 flares and 30 chaff on the UH-60M and HH-60M, 60 flares and 60 chaff on the MH-60M and DAP, 120 flares and 60 chaff on the HH-60G/M
 - One press of the countermeasure key now releases one flare from every bucket: two on most aircraft, four on the HH-60G/M
 - Flares and chaff have the launch sound of the AH-64D, courtesy of its team
 - Flares now leave downward and chaff upward, each from its own bucket
 - Add DISP ARMED, DISP GO BYPASS, CHAFF LOW and CHAFF OUT advisories
 - Add an H-60 CONFIG line to the IVHMS page that shows whether the aircraft is as it shipped, or another addon has changed how part of it works. Liveries do not count, and it only reports: nothing is changed or blocked
 - Write the same check to the RPT log for troubleshooting
 - Add a weapon action switch (WAS) to the DAP and the MH-60S with pylons: WAS Left and WAS Right select what that pylon carries, and pressing the same side again selects nothing. Both pilots work the same selection
 - Add WAS Fore and WAS Aft, which step through the rocket types on the DAP's selected pylon
 - An FMS showing a weapons page follows the WAS to the page of the weapon selected
 - The DAP and the MH-60S with pylons now start with no weapon selected when the first pilot gets in
 - Add Fire 30MM and Fire Miniguns keybinds for the DAP's pilots: they fire while held, whatever weapon is selected, and still need Master Arm
 - Fire Selected Weapon no longer stops by itself after 10 seconds: it fires until released, and stops if the pilot leaves the seat or selects another weapon
 - The pilots' weapons no longer fire on the ground, unless the new WOW OVERRIDE key on the FMS WEAPONS page is ON; flares and chaff stay held on the ground either way, and the laser and door guns are not affected
 - Add SINGLE and RIPPLE keys to the FMS ROCKETS page for the unguided rockets' fire mode
 - The LRF/D key on the FMS LASER CONTROL page now fires and stops the laser while its Master Arm is on, and reads ON only while the laser is firing
 - Remove the leftover countermeasure readout from the FMS WEAPONS page
 - Remove the Next Weapon keybind: use the WAS or the game's Weapon Group keys
 - Rename the Release Chaff keybind to Dispense Chaff, and list the H-60 Weapons keybinds alphabetically
 - Remove the Fire APKWS keybind: select APKWS and use Fire Selected Weapon
 - The M230 is now carried on the left station only; missions with one on the right need it moved to the left
 - The MH-60S now takes APKWS as its only rockets, and its three loadout presets with unguided rockets are removed; missions with other rockets on it need changing
 - The editor now takes off rockets in zones B and E when that side has no zone A pod, and says so; before, they stayed on in the editor and were only removed once the mission started

_Rebuilt 2026-12-31 16:57 UTC by [this run](https://github.com/Project-Hatchet/H-60/actions/runs/53003809920)._
