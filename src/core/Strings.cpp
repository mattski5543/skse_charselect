// CharSelect's text and its translations (see Strings.h).

#include "core/Strings.h"

#include <algorithm>
#include <atomic>
#include <charconv>

namespace charselect::strings
{
	namespace
	{
		// The English text, in the order of Str.
		constexpr std::array<Entry, static_cast<std::size_t>(Str::kCount)> kEnglish{ {
			{ Str::kNewGame, "$CharSelect_NewGame", "NEW GAME" },
			{ Str::kLoad, "$CharSelect_Load", "LOAD" },
			{ Str::kMainMenu, "$CharSelect_MainMenu", "MAIN MENU" },
			{ Str::kQuit, "$CharSelect_Quit", "QUIT" },
			{ Str::kEnter, "$CharSelect_Enter", "ENTER" },
			{ Str::kLoading, "$CharSelect_Loading", "LOADING" },
			{ Str::kLevelRace, "$CharSelect_LevelRace", "Level {0} {1}" },
			{ Str::kDate, "$CharSelect_Date", "{0} {1} {2}" },
			{ Str::kJan, "$CharSelect_Jan", "Jan" },
			{ Str::kFeb, "$CharSelect_Feb", "Feb" },
			{ Str::kMar, "$CharSelect_Mar", "Mar" },
			{ Str::kApr, "$CharSelect_Apr", "Apr" },
			{ Str::kMay, "$CharSelect_May", "May" },
			{ Str::kJun, "$CharSelect_Jun", "Jun" },
			{ Str::kJul, "$CharSelect_Jul", "Jul" },
			{ Str::kAug, "$CharSelect_Aug", "Aug" },
			{ Str::kSep, "$CharSelect_Sep", "Sep" },
			{ Str::kOct, "$CharSelect_Oct", "Oct" },
			{ Str::kNov, "$CharSelect_Nov", "Nov" },
			{ Str::kDec, "$CharSelect_Dec", "Dec" },
			{ Str::kAppearanceNotSaved, "$CharSelect_AppearanceNotSaved", "Appearance not saved yet. Load this character once to update it." },
			{ Str::kLegendChoose, "$CharSelect_LegendChoose", "Choose" },
			{ Str::kLegendSelect, "$CharSelect_LegendSelect", "Select" },
			{ Str::kLegendBack, "$CharSelect_LegendBack", "Back" },
			{ Str::kLegendEnter, "$CharSelect_LegendEnter", "Enter" },
			{ Str::kLegendLoad, "$CharSelect_LegendLoad", "Load" },
			{ Str::kLegendMenu, "$CharSelect_LegendMenu", "Menu" },
			{ Str::kLegendLayout, "$CharSelect_LegendLayout", "Layout" },
			{ Str::kLegendMove, "$CharSelect_LegendMove", "Move" },
			{ Str::kLegendSave, "$CharSelect_LegendSave", "Save" },
			{ Str::kLegendCancel, "$CharSelect_LegendCancel", "Cancel" },
			{ Str::kLegendTurn, "$CharSelect_LegendTurn", "Turn" },
			{ Str::kLegendRaiseLower, "$CharSelect_LegendRaiseLower", "Raise / lower" },
			{ Str::kLegendTilt, "$CharSelect_LegendTilt", "Tilt" },
			{ Str::kLegendNext, "$CharSelect_LegendNext", "Next" },
			{ Str::kLegendCharacter, "$CharSelect_LegendCharacter", "Character" },
			{ Str::kLegendCamera, "$CharSelect_LegendCamera", "Camera" },
			{ Str::kKeyEnter, "$CharSelect_KeyEnter", "Enter" },
			{ Str::kKeyTab, "$CharSelect_KeyTab", "Tab" },
			{ Str::kKeyEsc, "$CharSelect_KeyEsc", "Esc" },
			{ Str::kSplashLoading, "$CharSelect_SplashLoading", "Loading" },
			{ Str::kSplashCharacters, "$CharSelect_SplashCharacters", "Loading characters" },
			{ Str::kSplashCharactersCount, "$CharSelect_SplashCharactersCount", "Loading characters  {0} / {1}" },
			{ Str::kEditTitle, "$CharSelect_EditTitle", "LAYOUT" },
			{ Str::kEditStep, "$CharSelect_EditStep", "STEP" },
			{ Str::kStepFine, "$CharSelect_StepFine", "FINE" },
			{ Str::kStepNormal, "$CharSelect_StepNormal", "NORMAL" },
			{ Str::kStepCoarse, "$CharSelect_StepCoarse", "COARSE" },
			{ Str::kEditPose, "$CharSelect_EditPose", "POSE" },
			{ Str::kEditSelected, "$CharSelect_EditSelected", "SELECTED" },
			{ Str::kEditSeat, "$CharSelect_EditSeat", "SEAT" },
			{ Str::kEditHeadwear, "$CharSelect_EditHeadwear", "HEADWEAR" },
			{ Str::kShown, "$CharSelect_Shown", "shown" },
			{ Str::kHidden, "$CharSelect_Hidden", "hidden" },
			{ Str::kTurnLeft, "$CharSelect_TurnLeft", "TURN L" },
			{ Str::kTurnRight, "$CharSelect_TurnRight", "TURN R" },
			{ Str::kRaise, "$CharSelect_Raise", "RAISE" },
			{ Str::kLower, "$CharSelect_Lower", "LOWER" },
			{ Str::kTiltUp, "$CharSelect_TiltUp", "TILT UP" },
			{ Str::kTiltDown, "$CharSelect_TiltDown", "TILT DN" },
			{ Str::kSaveClose, "$CharSelect_SaveClose", "SAVE & CLOSE" },
			{ Str::kCancel, "$CharSelect_Cancel", "CANCEL" },
			{ Str::kReset, "$CharSelect_Reset", "RESET TO DEFAULT" },
			{ Str::kResetConfirm, "$CharSelect_ResetConfirm", "CLICK AGAIN" },
			{ Str::kCamera, "$CharSelect_Camera", "Camera" },
			{ Str::kCameraDetail, "$CharSelect_CameraDetail", "x {0}  y {1}  z {2}   turn {3}\xC2\xB0   tilt {4}\xC2\xB0" },
			{ Str::kSlotDetail, "$CharSelect_SlotDetail", "x {0}  y {1}  z {2}   facing {3}\xC2\xB0" },
			{ Str::kKindPlaceholder, "$CharSelect_KindPlaceholder", "placeholder" },
			{ Str::kKindAsleep, "$CharSelect_KindAsleep", "asleep" },
			{ Str::kKindSeated, "$CharSelect_KindSeated", "seated" },
			{ Str::kKindStanding, "$CharSelect_KindStanding", "standing" },
			{ Str::kUsesSeat, "$CharSelect_UsesSeat", "Uses a seat." },
			{ Str::kPoseNeedsSeat, "$CharSelect_PoseNeedsSeat", "This pose needs a seat." },
			{ Str::kNone, "$CharSelect_None", "none" },
			{ Str::kPlacedFurniture, "$CharSelect_PlacedFurniture", "placed furniture" },
			{ Str::kPoseMarker, "$CharSelect_PoseMarker", "pose marker" },
			{ Str::kFurniture, "$CharSelect_Furniture", "furniture {0}" },
			{ Str::kNeedsRaceMenu, "$CharSelect_NeedsRaceMenu", "CharSelect needs RaceMenu, which isn't installed or didn't load. Showing the main menu instead." },
			{ Str::kNewGameFailed, "$CharSelect_NewGameFailed", "Could not start a new game. Use the main menu instead." },
			{ Str::kLobbyFailed, "$CharSelect_LobbyFailed", "Could not load the character select screen. See CharSelect.log for details." },
			{ Str::kNoCharacters, "$CharSelect_NoCharacters", "No saved characters found." },
			{ Str::kMenuFileMissing, "$CharSelect_MenuFileMissing",
				"Its menu file (Interface\\CharSelectMenu.swf) couldn't be loaded, so the main menu is shown instead. Reinstalling CharSelect should fix this." },
			{ Str::kSaveLoadFailed, "$CharSelect_SaveLoadFailed", "That save couldn't be loaded, so the game returned to the main menu. Press {0} for the character select." },
			{ Str::kHotkeyName, "$CharSelect_HotkeyName", "the CharSelect hotkey (iLobbyHotkey)" },
			{ Str::kLobbyCellFallback, "$CharSelect_LobbyCellFallback",
				"The location set in CharSelect.ini (sLobbyCell = {0}) couldn't be loaded, so another one is shown. Check its spelling, and that the mod it comes from is installed." },
			{ Str::kLayoutSaveFailed, "$CharSelect_LayoutSaveFailed", "Couldn't save the layout. Your changes are still there: try SAVE & CLOSE again. See CharSelect.log." },
			{ Str::kLayoutResetFailed, "$CharSelect_LayoutResetFailed", "Couldn't reset the layout. See CharSelect.log." },
		} };

		constexpr bool InOrder()
		{
			for (std::size_t i = 0; i < kEnglish.size(); ++i) {
				if (static_cast<std::size_t>(kEnglish[i].str) != i) {
					return false;
				}
			}
			return true;
		}
		static_assert(InOrder(), "kEnglish must list every Str in the enum's order");

		std::atomic<std::shared_ptr<const Translation>> g_active;

		void AppendUtf8(std::string& a_out, char32_t a_cp)
		{
			if (a_cp < 0x80) {
				a_out += static_cast<char>(a_cp);
			} else if (a_cp < 0x800) {
				a_out += static_cast<char>(0xC0 | (a_cp >> 6));
				a_out += static_cast<char>(0x80 | (a_cp & 0x3F));
			} else if (a_cp < 0x10000) {
				a_out += static_cast<char>(0xE0 | (a_cp >> 12));
				a_out += static_cast<char>(0x80 | ((a_cp >> 6) & 0x3F));
				a_out += static_cast<char>(0x80 | (a_cp & 0x3F));
			} else {
				a_out += static_cast<char>(0xF0 | (a_cp >> 18));
				a_out += static_cast<char>(0x80 | ((a_cp >> 12) & 0x3F));
				a_out += static_cast<char>(0x80 | ((a_cp >> 6) & 0x3F));
				a_out += static_cast<char>(0x80 | (a_cp & 0x3F));
			}
		}

		// UTF-16 to UTF-8; an unpaired surrogate becomes U+FFFD.
		std::string Utf8(std::u16string_view a_text)
		{
			std::string out;
			out.reserve(a_text.size());
			for (std::size_t i = 0; i < a_text.size(); ++i) {
				const char16_t c = a_text[i];
				if (c >= 0xD800 && c <= 0xDBFF && i + 1 < a_text.size() && a_text[i + 1] >= 0xDC00 && a_text[i + 1] <= 0xDFFF) {
					AppendUtf8(out, 0x10000 + ((static_cast<char32_t>(c) - 0xD800) << 10) + (a_text[i + 1] - 0xDC00));
					++i;
				} else if (c >= 0xD800 && c <= 0xDFFF) {
					AppendUtf8(out, 0xFFFD);
				} else {
					AppendUtf8(out, c);
				}
			}
			return out;
		}

		// UTF-8 to UTF-16, for text this file holds (valid UTF-8).
		std::u16string Utf16(std::string_view a_text)
		{
			std::u16string out;
			for (std::size_t i = 0; i < a_text.size();) {
				const auto c = static_cast<unsigned char>(a_text[i]);
				const int  extra = c < 0x80 ? 0 : c < 0xE0 ? 1 : c < 0xF0 ? 2 : 3;
				char32_t   cp = extra == 0 ? c : extra == 1 ? (c & 0x1F) : extra == 2 ? (c & 0x0F) : (c & 0x07);
				for (int k = 1; k <= extra && i + k < a_text.size(); ++k) {
					cp = (cp << 6) | (static_cast<unsigned char>(a_text[i + k]) & 0x3F);
				}
				i += extra + 1;
				if (cp >= 0x10000) {
					out += static_cast<char16_t>(0xD800 + ((cp - 0x10000) >> 10));
					out += static_cast<char16_t>(0xDC00 + ((cp - 0x10000) & 0x3FF));
				} else {
					out += static_cast<char16_t>(cp);
				}
			}
			return out;
		}

		std::optional<Str> FindKey(std::string_view a_key)
		{
			for (std::size_t i = 0; i < kEnglish.size(); ++i) {
				if (kEnglish[i].key == a_key) {
					return static_cast<Str>(i);
				}
			}
			return std::nullopt;
		}
	}

	std::span<const Entry> English()
	{
		return kEnglish;
	}

	std::optional<Translation> Translation::Parse(std::span<const std::byte> a_bytes, std::string& a_error)
	{
		if (a_bytes.size() < 2 || a_bytes[0] != std::byte{ 0xFF } || a_bytes[1] != std::byte{ 0xFE }) {
			a_error = "not UCS-2 LE with a BOM (save it as \"UTF-16 LE\" or \"UCS-2 LE BOM\")";
			return std::nullopt;
		}
		std::u16string text((a_bytes.size() - 2) / 2, u'\0');
		for (std::size_t i = 0; i < text.size(); ++i) {
			text[i] = static_cast<char16_t>(std::to_integer<unsigned>(a_bytes[2 + 2 * i]) | (std::to_integer<unsigned>(a_bytes[3 + 2 * i]) << 8));
		}

		Translation out;
		std::u16string_view rest(text);
		while (!rest.empty()) {
			const auto end = rest.find(u'\n');
			auto       line = rest.substr(0, end);
			rest = end == std::u16string_view::npos ? std::u16string_view{} : rest.substr(end + 1);
			if (!line.empty() && line.back() == u'\r') {
				line.remove_suffix(1);
			}
			// As the game reads them: a '$' key, the text after the last tab
			// (any tabs or spaces before it aren't part of the key).
			const auto tab = line.rfind(u'\t');
			if (line.empty() || line.front() != u'$' || tab == std::u16string_view::npos || tab < 2) {
				continue;
			}
			auto keyText = line.substr(0, tab);
			while (keyText.size() > 1 && (keyText.back() == u'\t' || keyText.back() == u' ')) {
				keyText.remove_suffix(1);
			}
			const auto key = Utf8(keyText);
			if (const auto str = FindKey(key)) {
				// An emptied line stays English rather than a blank button.
				if (const auto value = line.substr(tab + 1); !value.empty()) {
					out._texts[static_cast<std::size_t>(*str)] = Utf8(value);
				}
			} else {
				out._unknown.push_back(key);
			}
		}
		return out;
	}

	std::optional<std::string_view> Translation::Find(Str a_str) const
	{
		const auto& text = _texts[static_cast<std::size_t>(a_str)];
		return text ? std::optional<std::string_view>(*text) : std::nullopt;
	}

	std::size_t Translation::Found() const
	{
		return static_cast<std::size_t>(std::ranges::count_if(_texts, [](const auto& a_text) { return a_text.has_value(); }));
	}

	void Use(std::shared_ptr<const Translation> a_translation)
	{
		g_active.store(std::move(a_translation));
	}

	std::string Get(Str a_str)
	{
		if (const auto active = g_active.load()) {
			if (const auto text = active->Find(a_str)) {
				return std::string(*text);
			}
		}
		return std::string(kEnglish[static_cast<std::size_t>(a_str)].english);
	}

	std::string Get(Str a_str, std::initializer_list<std::string_view> a_values)
	{
		return Fill(Get(a_str), a_values);
	}

	std::string Fill(std::string_view a_text, std::initializer_list<std::string_view> a_values)
	{
		std::string out;
		out.reserve(a_text.size());
		for (std::size_t i = 0; i < a_text.size(); ++i) {
			if (a_text[i] == '{') {
				const auto close = a_text.find('}', i + 1);
				std::size_t index = 0;
				if (close != std::string_view::npos && close > i + 1) {
					const auto digits = a_text.substr(i + 1, close - i - 1);
					const auto [ptr, ec] = std::from_chars(digits.data(), digits.data() + digits.size(), index);
					if (ec == std::errc{} && ptr == digits.data() + digits.size() && index < a_values.size()) {
						out += *(a_values.begin() + index);
						i = close;
						continue;
					}
				}
			}
			out += a_text[i];
		}
		return out;
	}

	std::vector<std::byte> EnglishFile()
	{
		std::u16string text;
		for (const auto& entry : kEnglish) {
			text += Utf16(entry.key);
			text += u'\t';
			text += Utf16(entry.english);
			text += u"\r\n";
		}
		std::vector<std::byte> out{ std::byte{ 0xFF }, std::byte{ 0xFE } };
		out.reserve(2 + text.size() * 2);
		for (const char16_t c : text) {
			out.push_back(static_cast<std::byte>(c & 0xFF));
			out.push_back(static_cast<std::byte>(c >> 8));
		}
		return out;
	}
}
