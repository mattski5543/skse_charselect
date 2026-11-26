// Tests for keeping OBody off the lobby's characters: finding its markers in
// a saved look, and the markers every lobby character gets.

#include "core/OBody.h"

#include <catch2/catch_test_macros.hpp>

#include <nlohmann/json.hpp>

using namespace charselect::obody;
using json = nlohmann::json;

namespace
{
	json Morph(const std::string& a_name, std::initializer_list<std::pair<const char*, double>> a_keys)
	{
		json keys = json::array();
		for (const auto& [key, value] : a_keys) {
			keys.push_back({ { "key", key }, { "value", value } });
		}
		return { { "name", a_name }, { "keys", keys } };
	}
}

TEST_CASE("OBody's distribution keys are found in a saved look", "[obody]")
{
	SECTION("the default key, among body sliders")
	{
		const json preset = { { "bodyMorphs", json::array({ Morph("Breasts", { { "OBody", 0.5 }, { "OClothe", -0.1 } }),
												   Morph("obody_processed", { { "OBody", 1.0 } }), Morph("Waist", { { "RaceMenuMorphsCBBE.esp", 0.2 } }) }) } };
		CHECK(DistributionKeys(preset) == std::vector<std::string>{ "obody_processed" });
		CHECK(BodyMorphCount(preset) == 3);
	}
	SECTION("a key after OBody's bodies were reset")
	{
		const json preset = { { "bodyMorphs", json::array({ Morph("obody_processed3", { { "OBody", 1.0 } }) }) } };
		CHECK(DistributionKeys(preset) == std::vector<std::string>{ "obody_processed3" });
	}
	SECTION("only under OBody's key, and only the key's own names")
	{
		const json preset = { { "bodyMorphs", json::array({ Morph("obody_processed", { { "SomeOtherMod", 1.0 } }),
												   Morph("obody_processed_x", { { "OBody", 1.0 } }), Morph("obody_blacklisted", { { "OBody", 1.0 } }),
												   Morph("obody_processed", { { "OClothe", 1.0 }, { "OBody", 1.0 } }) }) } };
		CHECK(DistributionKeys(preset) == std::vector<std::string>{ "obody_processed" });
	}
	SECTION("a look without OBody, or without body morphs")
	{
		CHECK(DistributionKeys({ { "bodyMorphs", json::array({ Morph("Waist", { { "RaceMenuMorphsCBBE.esp", 0.2 } }) }) } }).empty());
		CHECK(DistributionKeys(json::object()).empty());
		CHECK(BodyMorphCount(json::object()) == 0);
	}
	SECTION("malformed entries are skipped")
	{
		const json preset = { { "bodyMorphs", json::array({ 5, json::object(), { { "name", 3 } }, { { "name", "obody_processed" }, { "keys", "x" } },
												   { { "name", "obody_processed2" }, { "keys", json::array({ { { "key", 0 } }, { { "key", json::array() } } }) } },
												   { { "name", "obody_processed1" }, { "keys", json::array({ 1, { { "key", "OBody" } } }) } } }) } };
		CHECK(DistributionKeys(preset) == std::vector<std::string>{ "obody_processed1" });
		CHECK(DistributionKeys({ { "bodyMorphs", "x" } }).empty());
		CHECK(DistributionKeys(json::array()).empty());
	}
}

TEST_CASE("Every lobby character gets the default key, each saved key, and the blacklist marker", "[obody]")
{
	CHECK(LobbyMarkers({}) == std::vector<std::string>{ "obody_processed", "obody_blacklisted" });
	CHECK(LobbyMarkers({ {}, { "obody_processed" }, { "obody_processed2" }, { "obody_processed2" } }) ==
		  std::vector<std::string>{ "obody_processed", "obody_processed2", "obody_blacklisted" });
}
