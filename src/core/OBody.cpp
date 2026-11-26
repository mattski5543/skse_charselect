// Keeping OBody off the lobby's characters (see OBody.h).

#include "core/OBody.h"

#include <algorithm>
#include <string_view>

#include <nlohmann/json.hpp>

namespace charselect::obody
{
	namespace
	{
		// A preset's "bodyMorphs": [{ "name": ..., "keys": [{ "key": ..., "value": ... }] }].
		const nlohmann::json* BodyMorphs(const nlohmann::json& a_preset)
		{
			if (!a_preset.is_object()) {
				return nullptr;
			}
			const auto it = a_preset.find("bodyMorphs");
			return it != a_preset.end() && it->is_array() ? &*it : nullptr;
		}

		bool IsDistributionKey(std::string_view a_name)
		{
			const std::string_view prefix(kDefaultKey);
			return a_name.starts_with(prefix) &&
			       std::ranges::all_of(a_name.substr(prefix.size()), [](char c) { return c >= '0' && c <= '9'; });
		}
	}

	std::vector<std::string> DistributionKeys(const nlohmann::json& a_preset)
	{
		std::vector<std::string> out;
		const auto*              morphs = BodyMorphs(a_preset);
		if (!morphs) {
			return out;
		}
		for (const auto& morph : *morphs) {
			const auto name = morph.is_object() ? morph.find("name") : morph.end();
			const auto keys = morph.is_object() ? morph.find("keys") : morph.end();
			if (name == morph.end() || !name->is_string() || keys == morph.end() || !keys->is_array()) {
				continue;
			}
			const auto& text = name->get_ref<const std::string&>();
			const bool  underOBody = std::ranges::any_of(*keys, [](const nlohmann::json& a_key) {
				const auto key = a_key.is_object() ? a_key.find("key") : a_key.end();
				return key != a_key.end() && key->is_string() && key->get_ref<const std::string&>() == kMorphKey;
			});
			if (underOBody && IsDistributionKey(text) && std::ranges::find(out, text) == out.end()) {
				out.push_back(text);
			}
		}
		return out;
	}

	std::vector<std::string> LobbyMarkers(const std::vector<std::vector<std::string>>& a_keysPerCharacter)
	{
		std::vector<std::string> out{ kDefaultKey };
		for (const auto& keys : a_keysPerCharacter) {
			for (const auto& key : keys) {
				if (std::ranges::find(out, key) == out.end()) {
					out.push_back(key);
				}
			}
		}
		out.emplace_back(kBlacklisted);
		return out;
	}

	std::size_t BodyMorphCount(const nlohmann::json& a_preset)
	{
		const auto* morphs = BodyMorphs(a_preset);
		return morphs ? morphs->size() : 0;
	}
}
