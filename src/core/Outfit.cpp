// The outfit file and dressing (see Outfit.h).

#include "core/Outfit.h"

#include "core/Text.h"

#include <algorithm>
#include <array>
#include <format>

#include <nlohmann/json.hpp>

namespace charselect::outfit
{
	namespace
	{
		using json = nlohmann::json;

		struct Group
		{
			std::string_view name;
			std::uint32_t    slots;
		};

		// The names the file uses for hidden slots.
		constexpr std::array kGroups{ Group{ "head", kHeadwear } };
	}

	json ToJson(const Outfit& a_outfit)
	{
		json j = { { "version", Outfit::kVersion } };
		if (a_outfit.items) {
			j["items"] = sidecar::ToJson(*a_outfit.items);
		}
		if (a_outfit.hide) {
			json names = json::array();
			for (const auto& group : kGroups) {
				if ((*a_outfit.hide & group.slots) == group.slots) {
					names.push_back(group.name);
				}
			}
			j["hide"] = std::move(names);
		}
		return j;
	}

	Outfit FromJson(const json& a_json, std::vector<std::string>& a_warnings)
	{
		Outfit outfit;
		if (a_json.contains("items") && !a_json["items"].is_null()) {
			outfit.items.emplace();
			for (const auto& item : a_json["items"]) {
				outfit.items->push_back(sidecar::FormRefFromJson(item));
			}
		}
		if (a_json.contains("hide") && !a_json["hide"].is_null()) {
			std::uint32_t hidden = 0;
			for (const auto& value : a_json["hide"]) {
				const auto name = text::Lower(value.get<std::string>());
				const auto it = std::ranges::find(kGroups, std::string_view(name), &Group::name);
				if (it == kGroups.end()) {
					a_warnings.push_back(std::format("unknown hide value '{}' (known: head)", name));
					continue;
				}
				hidden |= it->slots;
			}
			outfit.hide = hidden;
		}
		return outfit;
	}

	std::uint32_t HiddenSlots(const Outfit& a_outfit, bool a_hideHeadwear)
	{
		return a_outfit.hide.value_or(a_hideHeadwear ? kHeadwear : 0);
	}

	std::string HiddenNames(std::uint32_t a_hidden)
	{
		std::string names;
		for (const auto& group : kGroups) {
			if ((a_hidden & group.slots) == group.slots) {
				names += (names.empty() ? "" : ", ") + std::string(group.name);
			}
		}
		return names.empty() ? "none" : names;
	}

	std::string Describe(const Outfit& a_outfit, bool a_hideHeadwear)
	{
		return std::format("{}; hidden slots: {}", a_outfit.items ? std::format("{} items of its own", a_outfit.items->size()) : std::string("as saved"),
			HiddenNames(HiddenSlots(a_outfit, a_hideHeadwear)));
	}

	std::vector<FormRef> Dress(const std::vector<FormRef>& a_saved, const Outfit& a_outfit, std::uint32_t a_hidden,
		const std::function<std::uint32_t(const FormRef&)>& a_slotsOf, std::vector<FormRef>* a_leftOut)
	{
		std::vector<FormRef> wear;
		constexpr auto kBody = SlotBit(32);
		for (const auto& item : a_outfit.items ? *a_outfit.items : a_saved) {
			const auto slots = a_slotsOf(item);
			if ((slots & kBody) == 0 && (slots & a_hidden) != 0) {
				if (a_leftOut) {
					a_leftOut->push_back(item);
				}
			} else {
				wear.push_back(item);
			}
		}
		return wear;
	}
}
