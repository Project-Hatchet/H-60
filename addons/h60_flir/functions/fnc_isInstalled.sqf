/*
 * hct_h60_flir_fnc_isInstalled
 *
 * Whether the aircraft has a FLIR turret fitted (the same test as the MFD's FLIR page).
 *
 * params [(object) vehicle]
 * returns (boolean)
 */

params ["_vehicle"];

hasPilotCamera _vehicle && {
  (_vehicle animationSourcePhase "FLIR_HIDE") != 1
  || {(_vehicle animationSourcePhase "HH60GFlir_show") != 0}
}
