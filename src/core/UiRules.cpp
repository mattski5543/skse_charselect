// Select screen helpers (see UiRules.h).

#include "core/UiRules.h"

#include "core/Strings.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>

namespace charselect::ui
{
	std::string FriendlyDate(const std::string& a_when)
	{
		using strings::Str;
		if (a_when.size() < 10) {
			return a_when;
		}
		const int month = std::atoi(a_when.substr(5, 2).c_str());
		const int day = std::atoi(a_when.substr(8, 2).c_str());
		if (month < 1 || month > 12) {
			return a_when;
		}
		const auto name = strings::Get(static_cast<Str>(static_cast<int>(Str::kJan) + month - 1));
		return strings::Get(Str::kDate, { std::to_string(day), name, a_when.substr(0, 4) });
	}

	bool IsOtherModsHudMenu(std::string_view a_name, bool a_alwaysOpen)
	{
		// Every menu the game registers (CommonLibSSE-NG's MENU_NAMEs), and the
		// lobby's own.
		static constexpr std::array<std::string_view, 37> kNotOthers{ "BarterMenu", "Book Menu", "Console", "Console Native UI Menu",
			"ContainerMenu", "Crafting Menu", "Creation Club Menu", "Credits Menu", "Cursor Menu", "Dialogue Menu", "Fader Menu",
			"FavoritesMenu", "GiftMenu", "HUD Menu", "InventoryMenu", "Journal Menu", "Kinect Menu", "LevelUp Menu", "LoadWaitSpinner",
			"Loading Menu", "Lockpicking Menu", "MagicMenu", "Main Menu", "MapMenu", "MessageBoxMenu", "Mist Menu", "Mod Manager Menu",
			"RaceSex Menu", "SafeZoneMenu", "Sleep/Wait Menu", "StatsMenu", "TitleSequence Menu", "Training Menu", "Tutorial Menu",
			"TweenMenu", "WSActivateRollover", "CharSelectMenu" };
		return a_alwaysOpen && !a_name.empty() && std::ranges::find(kNotOthers, a_name) == kNotOthers.end();
	}

	PadButtons ChoosePadButtons(int a_setting, bool a_playStationPad)
	{
		switch (a_setting) {
		case 1:
			return PadButtons::kXbox;
		case 2:
			return PadButtons::kPlayStation;
		default:
			return a_playStationPad ? PadButtons::kPlayStation : PadButtons::kXbox;
		}
	}

	float EditorRowStep(const Frame& a_frame, std::size_t a_rows)
	{
		if (a_rows == 0) {
			return EditorList::kRoomyStep;
		}
		const float room = a_frame.bottom - EditorList::kMargin - a_frame.FromTop(EditorList::kTop) - EditorList::kBelow;
		const float step = std::floor(room / static_cast<float>(a_rows));
		return std::clamp(step, EditorList::kTightStep, EditorList::kRoomyStep);
	}

	std::optional<std::size_t> StepSelection(const std::vector<std::size_t>& a_order, std::size_t a_selected, int a_dir)
	{
		const auto it = std::ranges::find(a_order, a_selected);
		if (it == a_order.end()) {
			return std::nullopt;
		}
		const auto pos = static_cast<std::size_t>(it - a_order.begin());
		if (a_dir < 0 && pos > 0) {
			return a_order[pos - 1];
		}
		if (a_dir > 0 && pos + 1 < a_order.size()) {
			return a_order[pos + 1];
		}
		return std::nullopt;
	}

	bool KeyRepeat::Due(std::uint32_t a_button, float a_held)
	{
		auto& next = _next[a_button];
		if (a_held < kDelay) {
			next = kDelay;
			return false;
		}
		if (a_held >= next) {
			next = a_held + kRate;
			return true;
		}
		return false;
	}
}
