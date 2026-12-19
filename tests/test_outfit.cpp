// Tests for the outfit file and how a lobby character is dressed from it.

#include "core/Outfit.h"

#include <catch2/catch_test_macros.hpp>

#include <nlohmann/json.hpp>

using namespace charselect::outfit;
using json = nlohmann::json;

namespace
{
	const FormRef kHelmet{ "Skyrim.esm", 0x12E4D, "Iron Helmet", "" };
	const FormRef kHood{ "Skyrim.esm", 0xC5D10, "Black Hood", "" };
	const FormRef kCirclet{ "Skyrim.esm", 0x166FF, "Silver Circlet", "" };
	const FormRef kCuirass{ "Skyrim.esm", 0x12E49, "Iron Armor", "" };
	const FormRef kBoots{ "Skyrim.esm", 0x12E4B, "Iron Boots", "" };
	const FormRef kSword{ "Skyrim.esm", 0x12EB7, "Iron Sword", "right" };
	const FormRef kEars{ "Ears.esp", 0x801, "Elf Ears", "" };

	// What the game would say each piece covers.
	std::uint32_t SlotsOf(const FormRef& a_item)
	{
		if (a_item == kHelmet) {
			return SlotBit(30) | SlotBit(31);
		}
		if (a_item == kHood) {
			return SlotBit(31);
		}
		if (a_item == kCirclet) {
			return SlotBit(42);
		}
		if (a_item == kCuirass) {
			return SlotBit(32);
		}
		if (a_item == kBoots) {
			return SlotBit(37);
		}
		if (a_item == kEars) {
			return SlotBit(43);
		}
		return 0;  // the sword
	}

	const std::vector<FormRef> kSaved{ kHelmet, kCuirass, kBoots, kSword };
}

TEST_CASE("Without a file a character is dressed as saved, with the INI's default", "[outfit]")
{
	const Outfit none;
	CHECK(none.Empty());
	CHECK(Dress(kSaved, none, HiddenSlots(none, false), SlotsOf) == kSaved);

	std::vector<FormRef> leftOut;
	CHECK(Dress(kSaved, none, HiddenSlots(none, true), SlotsOf, &leftOut) == std::vector{ kCuirass, kBoots, kSword });
	CHECK(leftOut == std::vector{ kHelmet });
}

TEST_CASE("Headwear is helmets, hoods and circlets, not other head pieces", "[outfit]")
{
	const std::vector saved{ kHood, kCirclet, kEars, kCuirass };
	CHECK(Dress(saved, {}, kHeadwear, SlotsOf) == std::vector{ kEars, kCuirass });
}

TEST_CASE("A character's own choice of hidden slots wins over the INI's", "[outfit]")
{
	Outfit shown;
	shown.hide = 0;
	CHECK_FALSE(shown.Empty());
	CHECK(HiddenSlots(shown, true) == 0);
	CHECK(Dress(kSaved, shown, HiddenSlots(shown, true), SlotsOf) == kSaved);

	Outfit hidden;
	hidden.hide = kHeadwear;
	CHECK(HiddenSlots(hidden, false) == kHeadwear);
}

TEST_CASE("An outfit's own items replace the saved ones, hidden slots still left out", "[outfit]")
{
	Outfit own;
	own.items = std::vector{ kHood, kBoots };
	CHECK(Dress(kSaved, own, 0, SlotsOf) == std::vector{ kHood, kBoots });
	CHECK(Dress(kSaved, own, kHeadwear, SlotsOf) == std::vector{ kBoots });

	Outfit naked;
	naked.items = std::vector<FormRef>{};
	CHECK(Dress(kSaved, naked, 0, SlotsOf).empty());
}

TEST_CASE("A hooded robe stays on with the headwear hidden", "[outfit]")
{
	const FormRef robe{ "Skyrim.esm", 0x10D2B4, "Hooded Robes", "" };
	const auto    slotsOf = [&](const FormRef& a_item) { return a_item == robe ? SlotBit(31) | SlotBit(32) : SlotsOf(a_item); };
	CHECK(Dress({ kHood, robe, kBoots }, {}, kHeadwear, slotsOf) == std::vector{ robe, kBoots });
}

TEST_CASE("The outfit for the log", "[outfit]")
{
	CHECK(Describe({}, false) == "as saved; hidden slots: none");
	CHECK(Describe({}, true) == "as saved; hidden slots: head");
	Outfit own;
	own.items = std::vector{ kHood, kBoots };
	own.hide = 0;
	CHECK(Describe(own, true) == "2 items of its own; hidden slots: none");
}

TEST_CASE("Weapons are never left out", "[outfit]")
{
	CHECK(Dress({ kSword }, {}, ~0u, SlotsOf) == std::vector{ kSword });
}

TEST_CASE("The outfit file", "[outfit]")
{
	std::vector<std::string> warnings;

	SECTION("only what was chosen is written")
	{
		const auto j = ToJson(Outfit{});
		CHECK(j["version"] == Outfit::kVersion);
		CHECK_FALSE(j.contains("items"));
		CHECK_FALSE(j.contains("hide"));
	}
	SECTION("hidden slots by name")
	{
		Outfit o;
		o.hide = kHeadwear;
		CHECK(ToJson(o)["hide"] == json::array({ "head" }));
		o.hide = 0;
		CHECK(ToJson(o)["hide"] == json::array());
	}
	SECTION("survives a write and a read")
	{
		Outfit o;
		o.items = std::vector{ kHood, kSword };
		o.hide = kHeadwear;
		CHECK(FromJson(json::parse(ToJson(o).dump()), warnings) == o);

		Outfit shown;
		shown.hide = 0;
		CHECK(FromJson(ToJson(shown), warnings) == shown);

		Outfit naked;
		naked.items = std::vector<FormRef>{};
		CHECK(FromJson(ToJson(naked), warnings) == naked);
		CHECK(warnings.empty());
	}
	SECTION("names in any case; unknown ones are reported and left out")
	{
		const auto o = FromJson(json::parse(R"({ "hide": [ "HEAD", "tail" ] })"), warnings);
		CHECK(o.hide == kHeadwear);
		CHECK_FALSE(o.items);
		REQUIRE(warnings.size() == 1);
		CHECK(warnings[0].find("tail") != std::string::npos);
	}
	SECTION("null is the same as missing")
	{
		CHECK(FromJson(json::parse(R"({ "items": null, "hide": null })"), warnings).Empty());
	}
}

TEST_CASE("Hidden slots for the log", "[outfit]")
{
	CHECK(HiddenNames(0) == "none");
	CHECK(HiddenNames(kHeadwear) == "head");
}
