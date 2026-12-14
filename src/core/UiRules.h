#pragma once

// Select screen helpers, free of the game so they can be unit tested.

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace charselect::ui
{
	// The select screen is laid out on a 1280x720 stage (16:9), shown whole
	// and scaled to fit (Scaleform's "show all"). On a screen of another
	// shape, more shows around the stage: at the sides on a wider screen
	// (21:9, 32:9), above and below on a taller one (16:10, 4:3). A Frame is
	// the visible area in stage coordinates, and places what's laid out for
	// the stage against the screen's own edges.
	struct Frame
	{
		static constexpr float kStageW = 1280.0f;
		static constexpr float kStageH = 720.0f;

		float left{ 0.0f };
		float top{ 0.0f };
		float right{ kStageW };
		float bottom{ kStageH };

		[[nodiscard]] float Width() const { return right - left; }
		[[nodiscard]] float Height() const { return bottom - top; }
		[[nodiscard]] float CentreX() const { return (left + right) / 2.0f; }

		// A stage position, kept the same distance from the screen's edge.
		[[nodiscard]] float FromLeft(float a_x) const { return left + a_x; }
		[[nodiscard]] float FromTop(float a_y) const { return top + a_y; }
		[[nodiscard]] float FromRight(float a_x) const { return right - (kStageW - a_x); }
		[[nodiscard]] float FromBottom(float a_y) const { return bottom - (kStageH - a_y); }
	};

	// The buttons the legends show for a gamepad.
	enum class PadButtons
	{
		kXbox,
		kPlayStation,
	};
	// a_setting: iGamepadButtons (0 the controller's own, 1 Xbox, 2
	// PlayStation). a_playStationPad: the game is using a PlayStation
	// controller.
	[[nodiscard]] PadButtons ChoosePadButtons(int a_setting, bool a_playStationPad);

	// The layout editor panel's list of what to move: the camera, then each
	// character, one row each.
	struct EditorList
	{
		static constexpr float kTop = 76.0f;         // from the screen's top, below the panel's title
		static constexpr float kRoomyStep = 26.0f;   // between rows, when there's room
		static constexpr float kTightStep = 20.0f;   // the least, for many characters
		static constexpr float kMargin = 12.0f;      // left free at the screen's bottom
		// The panel under the list at its tallest (SelectMenu.cpp, BuildEdit):
		// rule and details 50, pose and outfit pickers and a note 134, the
		// move pad 70 above its centre and 102 below it to the save button,
		// then the save, cancel and reset buttons 66.
		static constexpr float kBelow = 422.0f;
	};

	// The step between the editor list's a_rows rows: roomy when it fits,
	// tighter for many characters, so the panel keeps within a_frame.
	[[nodiscard]] float EditorRowStep(const Frame& a_frame, std::size_t a_rows);

	// "2026-10-13 20:48:15" -> "13 Oct 2026", in the game's language;
	// anything else unchanged.
	[[nodiscard]] std::string FriendlyDate(const std::string& a_when);

	// Left/Right on the select screen: the slot next to a_selected in the
	// on-screen order a_order (a_dir -1 left, +1 right). nullopt at either
	// end (no wrap) or if a_selected isn't shown.
	[[nodiscard]] std::optional<std::size_t> StepSelection(const std::vector<std::size_t>& a_order, std::size_t a_selected, int a_dir);

	// While the lobby is up, other mods' HUD widgets drawn as their own menus
	// (STB Widgets and the like) are hidden along with the game's HUD. True
	// for such a menu: always open, and neither one of the game's own menus
	// nor ours.
	[[nodiscard]] bool IsOtherModsHudMenu(std::string_view a_name, bool a_alwaysOpen);

	// Held-button repeat for the layout editor's arrows (the press itself is
	// handled by the caller): nothing until held for kDelay, then once every
	// kRate.
	class KeyRepeat
	{
	public:
		static constexpr float kDelay = 0.35f;
		static constexpr float kRate = 0.07f;

		// a_held: how long this button has been held (0 on the press itself).
		// True when a repeat is due now.
		[[nodiscard]] bool Due(std::uint32_t a_button, float a_held);
		// A fresh press of a_button.
		void Reset(std::uint32_t a_button) { _next.erase(a_button); }

	private:
		std::unordered_map<std::uint32_t, float> _next;
	};
}
