#pragma once

// Keeping OBody NG off the lobby's characters, free of the game so it can be
// unit tested (see the OBody pitfall in docs/DEVELOPMENT.md).
//
// OBody gives every NPC it meets a body from its presets, and refits it when
// armor goes on or comes off. A lobby character already wears the body the
// player had, OBody's included (it's in the saved RaceMenu preset), so OBody
// must leave them alone. It does for an actor with two of its own markers,
// body morphs that change no mesh: its distribution key (the body is done)
// and obody_blacklisted (no refits).

#include <cstddef>
#include <string>
#include <vector>

#include <nlohmann/json_fwd.hpp>

namespace charselect::obody
{
	// The body morph key OBody keeps its morphs and markers under.
	inline constexpr const char* kMorphKey = "OBody";
	inline constexpr const char* kBlacklisted = "obody_blacklisted";
	// OBody's distribution key until its bodies are reset, which makes it
	// obody_processed1, obody_processed2 and so on.
	inline constexpr const char* kDefaultKey = "obody_processed";

	// The distribution keys a RaceMenu preset's body morphs carry (the one of
	// the save it was captured from), in the order found.
	[[nodiscard]] std::vector<std::string> DistributionKeys(const nlohmann::json& a_preset);

	// The markers for every lobby character: the default key, each key the
	// characters' presets carry (OBody uses the one of the last save loaded,
	// which the character played last has), and the blacklist marker. No
	// duplicates.
	[[nodiscard]] std::vector<std::string> LobbyMarkers(const std::vector<std::vector<std::string>>& a_keysPerCharacter);

	// How many body morph names a RaceMenu preset holds.
	[[nodiscard]] std::size_t BodyMorphCount(const nlohmann::json& a_preset);
}
