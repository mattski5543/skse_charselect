// Loading the translation for the game's language (see Translations.h).

#include "Translations.h"

#include "Config.h"
#include "core/Strings.h"

namespace charselect::translations
{
	namespace
	{
		// Far more than all of CharSelect's text in any language.
		constexpr std::size_t kMaxFileSize = 1024 * 1024;

		// sTextLanguage, or else the game's language setting, as the game
		// itself uses it to pick its own translation files.
		std::string Language()
		{
			if (const auto& chosen = config::Get().textLanguage; !chosen.empty()) {
				return chosen;
			}
			auto*      ini = RE::INISettingCollection::GetSingleton();
			const auto setting = ini ? ini->GetSetting("sLanguage:General") : nullptr;
			if (setting && setting->GetType() == RE::Setting::Type::kString && setting->data.s && *setting->data.s) {
				return setting->data.s;
			}
			return "ENGLISH";
		}

		std::optional<std::vector<std::byte>> ReadFile(const std::string& a_path)
		{
			RE::BSResourceNiBinaryStream file(a_path);
			if (!file.good() || !file.stream) {
				return std::nullopt;
			}
			std::vector<std::byte>      bytes;
			std::array<std::byte, 4096> chunk{};
			while (bytes.size() < kMaxFileSize) {
				std::uint64_t read = 0;
				file.stream->DoRead(chunk.data(), chunk.size(), read);
				if (read == 0) {
					break;
				}
				bytes.insert(bytes.end(), chunk.begin(), chunk.begin() + static_cast<std::ptrdiff_t>(read));
			}
			return bytes;
		}
	}

	void Load()
	{
		const auto language = Language();
		const auto path = std::format("Interface\\Translations\\CharSelect_{}.txt", language);
		const auto bytes = ReadFile(path);
		if (!bytes) {
			logger::info("Text: no {}; showing English", path);
			return;
		}
		std::string error;
		if (bytes->size() >= kMaxFileSize) {
			logger::warn("Text: {} is over {} KB; only its start is read", path, kMaxFileSize / 1024);
		}
		auto translation = strings::Translation::Parse(*bytes, error);
		if (!translation) {
			logger::warn("Text: {} not used: {}; showing English", path, error);
			return;
		}
		logger::info("Text: {} of {} strings from {}", translation->Found(), strings::English().size(), path);
		if (!translation->Unknown().empty()) {
			logger::info("Text: {} has {} keys CharSelect doesn't use (the first: {})", path, translation->Unknown().size(),
				translation->Unknown().front());
		}
		strings::Use(std::make_shared<const strings::Translation>(std::move(*translation)));
	}
}
