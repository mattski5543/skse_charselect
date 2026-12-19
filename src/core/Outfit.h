#pragma once

// What a character wears in the lobby, free of the game so it can be unit
// tested: the outfit file (SKSE\CharSelect\Outfits\<ID>.json) and how a
// character is dressed from it. Outfits.cpp reads and writes the file;
// Lobby.cpp dresses the characters.
//
// One way of dressing, always: take the outfit's own items (or, without
// any, the latest save's worn ones), leave out every piece covering a
// hidden body slot, and equip the rest. A character without a file is
// dressed as in their save, with the INI's default slots hidden.

#include "core/SidecarJson.h"

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <nlohmann/json_fwd.hpp>

namespace charselect::outfit
{
	using sidecar::FormRef;

	// A body slot as the game numbers them (30 to 61) as a bit of a slot
	// mask, the way the game keeps an armour's slots: slot 30 is bit 0.
	[[nodiscard]] constexpr std::uint32_t SlotBit(int a_slot) { return 1u << (a_slot - 30); }

	// Headwear: helmets and hoods (head 30, hair 31) and circlets (42).
	inline constexpr std::uint32_t kHeadwear = SlotBit(30) | SlotBit(31) | SlotBit(42);

	struct Outfit
	{
		static constexpr int kVersion = 1;

		// The items to wear; none: as in the latest save (the sidecar's worn list).
		std::optional<std::vector<FormRef>> items;
		// Body slots left out (a slot mask); none: the INI's default.
		std::optional<std::uint32_t> hide;

		// Nothing chosen: dressed as without a file.
		[[nodiscard]] bool Empty() const { return !items && !hide; }
		bool               operator==(const Outfit&) const = default;
	};

	// The file. Only what was chosen is written, and hidden slots by name
	// ("head"), so the file can be read and edited by hand.
	[[nodiscard]] nlohmann::json ToJson(const Outfit& a_outfit);
	// Missing fields stay unchosen. Names it doesn't know in "hide" are left
	// out and reported in a_warnings, ready to log. Throws
	// (nlohmann::json::exception or std::exception) on malformed values.
	[[nodiscard]] Outfit FromJson(const nlohmann::json& a_json, std::vector<std::string>& a_warnings);

	// The slots left out: the outfit's own choice, or the INI's default.
	[[nodiscard]] std::uint32_t HiddenSlots(const Outfit& a_outfit, bool a_hideHeadwear);
	// The hidden slots by name, for the log ("head"), or "none".
	[[nodiscard]] std::string HiddenNames(std::uint32_t a_hidden);
	// The outfit for the log: "as saved; hidden slots: head".
	[[nodiscard]] std::string Describe(const Outfit& a_outfit, bool a_hideHeadwear);

	// What the character wears: the outfit's items, or the saved ones,
	// without any piece covering a hidden slot. A piece covering the body
	// (slot 32) stays on all the same, so a hooded robe isn't left out with
	// the headwear. a_slotsOf gives an item's slot mask (0 for anything not
	// worn on the body, like a weapon, which is never left out). The
	// left-out pieces go to a_leftOut if given.
	[[nodiscard]] std::vector<FormRef> Dress(const std::vector<FormRef>& a_saved, const Outfit& a_outfit, std::uint32_t a_hidden,
		const std::function<std::uint32_t(const FormRef&)>& a_slotsOf, std::vector<FormRef>* a_leftOut = nullptr);
}
