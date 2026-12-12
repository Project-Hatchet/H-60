class CfgUserActions
{
	class hct_Help {
		displayName = "$STR_hct_h60_UI_HelpMode";
		tooltip = "$STR_hct_h60_ui_HelpMode_Tooltip";
		onActivate = "";		// _this is always true.
		onDeactivate = "call hct_h60_ui_fnc_keyHelp";		// _this is always false. Toggles on release, as the CBA keybind did.
		onAnalog = "";	// _this is the scalar analog value.
		analogChangeThreshold = 0.1; // Minimum change required to trigger the onAnalog EH (default: 0.01).
	};
};
class CfgDefaultKeysPresets
{
	class Arma2
	{
		class Mappings
		{
			hct_Help[] = {"0x1D130000 + 0x23"}; // Left Ctrl + H, the default the CBA keybind had
		};
	};
};
class UserActionGroups
{
	class hct_KeyBinds_Interface {
		name = "H-60 Interface"; // Display name of your category.
		isAddon = 1;
		group[] = {
		"hct_Help"
		}; // List of all actions inside this category.
	};
};
