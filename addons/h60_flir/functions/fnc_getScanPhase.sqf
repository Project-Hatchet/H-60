/*
 * hct_h60_flir_fnc_getScanPhase
 *
 * Where a scan is in its sweep now. Worked out from the mission time alone, so every
 * crew member's machine agrees without any traffic while the scan runs.
 *
 * params (array) scan state, see fnc_setScan
 * returns [(number) degrees right of the scan's centre, (number) 1 moving right / -1 moving left]
 */

params ["_startTime", "", "", "_startOffset", "_startDir", "_halfWidth", "_rate"];

private _travelled = _rate * (cba_missionTime - _startTime);

// Before the start time the EOS is still coming in from outside the sweep's edge
if (_travelled < 0) exitWith {[_startOffset + (_startDir * _travelled), _startDir]};

// One full cycle is right across the sweep and back: 4 half widths
private _phase = ([(3 * _halfWidth) - _startOffset, _startOffset + _halfWidth] select (_startDir > 0)) + _travelled;
_phase = _phase % (4 * _halfWidth);

if (_phase <= 2 * _halfWidth) then {
  [_phase - _halfWidth, 1]
} else {
  [(3 * _halfWidth) - _phase, -1]
}
