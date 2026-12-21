/*
 * hct_h60_misc_fnc_animateIncrement
 */

params [["_vehicle", objNull], "_animation", "_increment"];
if !(_vehicle isKindOf "hct_H60_base") exitWith {};

if (isClass (configOf _vehicle >> "AnimationSources" >> "searchlight_turn")) exitWith {
  private _phase = _vehicle animationSourcePhase _animation;
  _vehicle animateSource [_animation, _phase + _increment];
};

if (_animation in animationNames _vehicle) exitWith {
  private _phase = _vehicle animationPhase _animation;
  _vehicle animate [_animation, _phase + _increment];
};

#ifdef DEBUG_MODE_FULL
  diag_log [
    "hct_h60_misc_fnc_animateIncrement: Animation does not exist",
    typeOf _vehicle,
    _animation
  ];
#endif
