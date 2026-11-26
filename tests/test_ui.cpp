// Tests for the select screen helpers: screen edges, the editor's list,
// dates, left and right, key repeat.

#include "core/UiRules.h"

#include <catch2/catch_test_macros.hpp>

using namespace charselect::ui;

TEST_CASE("Gamepad buttons follow the controller unless set", "[ui]")
{
	CHECK(ChoosePadButtons(0, false) == PadButtons::kXbox);
	CHECK(ChoosePadButtons(0, true) == PadButtons::kPlayStation);
	CHECK(ChoosePadButtons(1, true) == PadButtons::kXbox);
	CHECK(ChoosePadButtons(2, false) == PadButtons::kPlayStation);
	CHECK(ChoosePadButtons(5, true) == PadButtons::kPlayStation);  // anything else: the controller's own
}

TEST_CASE("The layout editor's list fits up to nine characters", "[ui]")
{
	// The panel's lowest point: the list, then the rest at its tallest.
	const auto bottom = [](const Frame& a_frame, std::size_t a_rows) {
		return a_frame.FromTop(EditorList::kTop) + EditorRowStep(a_frame, a_rows) * static_cast<float>(a_rows) + EditorList::kBelow;
	};
	for (const Frame frame : { Frame{}, Frame{ 0, -40, 1280, 760 }, Frame{ -213, 0, 1493, 720 } }) {
		for (std::size_t characters = 1; characters <= 9; ++characters) {
			const auto rows = characters + 1;  // and the camera
			INFO(characters << " characters, screen height " << frame.Height());
			CHECK(bottom(frame, rows) <= frame.bottom - EditorList::kMargin);
			CHECK(EditorRowStep(frame, rows) >= EditorList::kTightStep);
		}
	}
	// Five characters (the default) keep the roomy rows.
	CHECK(EditorRowStep(Frame{}, 6) == EditorList::kRoomyStep);
	// A taller screen gives nine characters roomy rows too.
	CHECK(EditorRowStep(Frame{ 0, -40, 1280, 760 }, 10) == EditorList::kRoomyStep);
	CHECK(EditorRowStep(Frame{}, 0) == EditorList::kRoomyStep);
}

TEST_CASE("The select screen keeps to the screen's edges", "[ui]")
{
	SECTION("16:9: the stage is the screen")
	{
		const Frame f;
		CHECK(f.FromLeft(52) == 52);
		CHECK(f.FromTop(26) == 26);
		CHECK(f.FromRight(950) == 950);
		CHECK(f.FromBottom(688) == 688);
		CHECK(f.CentreX() == 640);
		CHECK(f.Width() == 1280);
		CHECK(f.Height() == 720);
	}
	SECTION("16:10: taller, 40 more above and below the stage")
	{
		const Frame f{ 0, -40, 1280, 760 };
		CHECK(f.FromTop(26) == -14);
		CHECK(f.FromBottom(688) == 728);
		CHECK(f.FromRight(950) == 950);
		CHECK(f.CentreX() == 640);
		CHECK(f.Height() == 800);
	}
	SECTION("21:9: wider, more at the sides")
	{
		const Frame f{ -213, 0, 1493, 720 };
		CHECK(f.FromLeft(52) == -161);
		CHECK(f.FromRight(950) == 1163);
		CHECK(f.FromBottom(688) == 688);
		CHECK(f.CentreX() == 640);
		CHECK(f.Width() == 1706);
	}
}

TEST_CASE("FriendlyDate", "[ui]")
{
	CHECK(FriendlyDate("2026-10-13 20:48:15") == "13 Oct 2026");
	CHECK(FriendlyDate("2026-01-05 00:00:00") == "5 Jan 2026");
	CHECK(FriendlyDate("1999-12-31") == "31 Dec 1999");
	CHECK(FriendlyDate("unknown") == "unknown");    // FormatFileTime's "no time"
	CHECK(FriendlyDate("") == "");
	CHECK(FriendlyDate("2026-13-01 00:00:00") == "2026-13-01 00:00:00");
	CHECK(FriendlyDate("2026-00-01 00:00:00") == "2026-00-01 00:00:00");
}

TEST_CASE("Left and right on the select screen", "[ui]")
{
	// Slots in on-screen order (the order the characters stand in).
	const std::vector<std::size_t> order{ 2, 0, 1 };
	CHECK(StepSelection(order, 0, -1) == 2u);
	CHECK(StepSelection(order, 0, 1) == 1u);
	CHECK_FALSE(StepSelection(order, 2, -1));  // no wrap at the left end
	CHECK_FALSE(StepSelection(order, 1, 1));   // or the right
	CHECK_FALSE(StepSelection(order, 7, 1));   // not shown
	CHECK_FALSE(StepSelection(order, 0, 0));
	CHECK_FALSE(StepSelection({}, 0, 1));
	CHECK_FALSE(StepSelection({ 4 }, 4, 1));
}

TEST_CASE("Key repeat in the editor", "[ui]")
{
	KeyRepeat repeat;
	SECTION("waits, then repeats at a steady rate")
	{
		CHECK_FALSE(repeat.Due(1, 0.0f));
		CHECK_FALSE(repeat.Due(1, 0.2f));
		CHECK(repeat.Due(1, 0.35f));
		CHECK_FALSE(repeat.Due(1, 0.38f));
		CHECK(repeat.Due(1, 0.45f));
		CHECK_FALSE(repeat.Due(1, 0.46f));
		CHECK(repeat.Due(1, 0.60f));
	}
	SECTION("a new press starts over")
	{
		CHECK(repeat.Due(1, 0.5f));
		CHECK_FALSE(repeat.Due(1, 0.0f));
		CHECK_FALSE(repeat.Due(1, 0.3f));
		CHECK(repeat.Due(1, 0.36f));
	}
	SECTION("buttons repeat independently")
	{
		CHECK(repeat.Due(1, 0.5f));
		CHECK_FALSE(repeat.Due(2, 0.1f));
		CHECK(repeat.Due(2, 0.4f));
		CHECK_FALSE(repeat.Due(1, 0.52f));
	}
	SECTION("a slow frame gives one repeat, not a burst")
	{
		CHECK(repeat.Due(1, 0.35f));
		CHECK(repeat.Due(1, 2.0f));
		CHECK_FALSE(repeat.Due(1, 2.01f));
	}
}

TEST_CASE("Key repeat reset on a fresh press", "[ui]")
{
	KeyRepeat repeat;
	CHECK(repeat.Due(1, 0.5f));
	repeat.Reset(1);
	CHECK_FALSE(repeat.Due(1, 0.1f));
	CHECK(repeat.Due(1, 0.36f));
}

TEST_CASE("Other mods' HUD menus hidden in the lobby", "[ui]")
{
	SECTION("a mod's always-open widget menu")
	{
		CHECK(IsOtherModsHudMenu("equipWidget_STB", true));
		CHECK(IsOtherModsHudMenu("TrueHUD", true));
	}
	SECTION("only menus that are always open")
	{
		CHECK_FALSE(IsOtherModsHudMenu("equipWidget_STB", false));
	}
	SECTION("never the game's own menus, nor the lobby's")
	{
		CHECK_FALSE(IsOtherModsHudMenu("HUD Menu", true));
		CHECK_FALSE(IsOtherModsHudMenu("Cursor Menu", true));
		CHECK_FALSE(IsOtherModsHudMenu("Fader Menu", true));
		CHECK_FALSE(IsOtherModsHudMenu("Loading Menu", true));
		CHECK_FALSE(IsOtherModsHudMenu("CharSelectMenu", true));
		CHECK_FALSE(IsOtherModsHudMenu("", true));
	}
}
