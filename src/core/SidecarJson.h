#pragma once

// The per-character sidecar file (SKSE\CharSelect\Characters\<ID>.json) and
// when to re-export a character's RaceMenu preset, free of the game so they
// can be unit tested. Sidecar.cpp captures the player and writes the file.

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include <nlohmann/json_fwd.hpp>

namespace charselect::sidecar
{
	struct FormRef
	{
		std::string   plugin;
		std::uint32_t localId{ 0 };
		std::string   name;  // for logs only
		std::string   hand;  // "left" or "right" for a weapon or spell in hand, else empty

		bool operator==(const FormRef&) const = default;
	};

	struct Sidecar
	{
		static constexpr int kVersion = 1;

		int                      version{ kVersion };
		std::uint32_t            characterId{ 0 };
		std::string              name;
		FormRef                  race;
		bool                     female{ false };
		std::string              preset;  // RaceMenu preset name, empty if never exported
		std::vector<FormRef>     worn;    // a weapon held in both hands is listed once per hand
		std::vector<FormRef>     spells;  // spells in hand (not powers or shouts)

		bool operator==(const Sidecar&) const = default;
	};

	// One item or a list of them, as the sidecar writes them (the outfit
	// file uses the same). FormRefFromJson throws on a malformed form ID.
	[[nodiscard]] nlohmann::json ToJson(const FormRef& a_ref);
	[[nodiscard]] nlohmann::json ToJson(const std::vector<FormRef>& a_refs);
	[[nodiscard]] FormRef        FormRefFromJson(const nlohmann::json& a_json);

	[[nodiscard]] nlohmann::json ToJson(const Sidecar& a_sidecar);
	// Missing fields keep their defaults. Throws (nlohmann::json::exception
	// or std::exception) on malformed values.
	[[nodiscard]] Sidecar FromJson(const nlohmann::json& a_json);

	// A character's preset is exported on every save and load, as their look
	// can change outside RaceMenu (OBody's body presets, weight). Their face
	// tint, which only RaceMenu changes, is exported again when it's missing,
	// when the last export is older than kTintExportInterval (it renders the
	// face, so not on every quicksave), or after RaceMenu closed.
	constexpr auto kTintExportInterval = std::chrono::minutes(5);
	[[nodiscard]] bool NeedsTintExport(bool a_tintMissing, std::optional<std::chrono::steady_clock::time_point> a_lastExport,
		std::chrono::steady_clock::time_point a_now, bool a_raceMenuDirty);
}
