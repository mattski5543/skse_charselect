// Each character's outfit file (see Outfits.h).

#include "Outfits.h"

#include "Paths.h"
#include "SaveIndex.h"
#include "core/Files.h"

#include <fstream>

#include <nlohmann/json.hpp>

namespace charselect::outfits
{
	outfit::Outfit Read(std::uint32_t a_characterId)
	{
		const auto      path = paths::OutfitPath(a_characterId);
		std::error_code ec;
		if (!path || !std::filesystem::exists(*path, ec)) {
			return {};
		}
		try {
			std::ifstream            in(*path, std::ios::binary);
			std::vector<std::string> warnings;
			auto                     outfit = outfit::FromJson(nlohmann::json::parse(in), warnings);
			for (const auto& warning : warnings) {
				logger::warn("Outfits: {}: {}", paths::ForLog(*path), warning);
			}
			return outfit;
		} catch (const std::exception& e) {
			logger::warn("Outfits: can't read {} ({}); dressed as saved", paths::ForLog(*path), e.what());
			return {};
		}
	}

	bool Write(std::uint32_t a_characterId, const outfit::Outfit& a_outfit)
	{
		const auto path = paths::OutfitPath(a_characterId);
		if (!path) {
			logger::error("Outfits: no folder for {}'s outfit", FormatCharacterId(a_characterId));
			return false;
		}
		if (a_outfit.Empty()) {
			std::error_code ec;
			std::filesystem::remove(*path, ec);
			if (ec) {
				logger::error("Outfits: can't remove {}: {}", paths::ForLog(*path), ec.message());
				return false;
			}
			return true;
		}
		std::string error;
		// replace: a stray invalid byte in an item's name becomes U+FFFD rather than an exception.
		if (!files::WriteAtomic(*path, outfit::ToJson(a_outfit).dump(2, ' ', false, nlohmann::json::error_handler_t::replace), error)) {
			logger::error("Outfits: failed to write {}: {}", paths::ForLog(*path), error);
			return false;
		}
		return true;
	}
}
