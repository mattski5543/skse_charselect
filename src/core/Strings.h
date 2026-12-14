#pragma once

// Every piece of text CharSelect shows in game, in English, and the
// translations that replace it. Translations are files in the game's own
// format, Interface\Translations\CharSelect_<LANGUAGE>.txt (UCS-2 LE with a
// BOM, one "$Key<TAB>text" per line), like other mods' (SkyUI's); the one for
// sTextLanguage, or else the game's language (sLanguage), is used. Any string
// a file lacks, or leaves empty, stays English. Text may have places for
// values, {0}, {1} and so on, which a translation can put in any order.

#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace charselect::strings
{
	enum class Str : std::uint16_t
	{
		// select screen
		kNewGame,
		kLoad,
		kMainMenu,
		kQuit,
		kEnter,
		kLoading,
		kLevelRace,
		kDate,
		kJan,
		kFeb,
		kMar,
		kApr,
		kMay,
		kJun,
		kJul,
		kAug,
		kSep,
		kOct,
		kNov,
		kDec,
		kAppearanceNotSaved,
		// button legend
		kLegendChoose,
		kLegendSelect,
		kLegendBack,
		kLegendEnter,
		kLegendLoad,
		kLegendMenu,
		kLegendLayout,
		kLegendMove,
		kLegendSave,
		kLegendCancel,
		kLegendTurn,
		kLegendRaiseLower,
		kLegendTilt,
		kLegendNext,
		kLegendCharacter,
		kLegendCamera,
		kKeyEnter,
		kKeyTab,
		kKeyEsc,
		// loading
		kSplashLoading,
		kSplashCharacters,
		kSplashCharactersCount,
		// layout editor
		kEditTitle,
		kEditStep,
		kStepFine,
		kStepNormal,
		kStepCoarse,
		kEditPose,
		kEditSelected,
		kEditSeat,
		kEditHeadwear,
		kShown,
		kHidden,
		kTurnLeft,
		kTurnRight,
		kRaise,
		kLower,
		kTiltUp,
		kTiltDown,
		kSaveClose,
		kCancel,
		kReset,
		kResetConfirm,
		kCamera,
		kCameraDetail,
		kSlotDetail,
		kKindPlaceholder,
		kKindAsleep,
		kKindSeated,
		kKindStanding,
		kUsesSeat,
		kPoseNeedsSeat,
		kNone,
		kPlacedFurniture,
		kPoseMarker,
		kFurniture,
		// messages
		kNeedsRaceMenu,
		kNewGameFailed,
		kLobbyFailed,
		kNoCharacters,
		kMenuFileMissing,
		kSaveLoadFailed,
		kHotkeyName,
		kLobbyCellFallback,
		kLayoutSaveFailed,
		kLayoutResetFailed,

		kCount
	};

	struct Entry
	{
		Str              str;
		std::string_view key;      // "$CharSelect_NewGame"
		std::string_view english;  // UTF-8
	};

	// Every string, in the order of Str (and of CharSelect_ENGLISH.txt).
	[[nodiscard]] std::span<const Entry> English();

	// A translation file's strings, as UTF-8 by key.
	class Translation
	{
	public:
		// a_bytes: a whole file in the game's format. Lines that aren't
		// "$Key<TAB>text" are skipped, as the game skips them. nullopt, with
		// a_error saying why, if it isn't UCS-2 LE with a BOM.
		static std::optional<Translation> Parse(std::span<const std::byte> a_bytes, std::string& a_error);

		// a_str's text in this file; nullopt if it lacks one.
		[[nodiscard]] std::optional<std::string_view> Find(Str a_str) const;
		[[nodiscard]] std::size_t Found() const;  // CharSelect strings it has
		[[nodiscard]] const std::vector<std::string>& Unknown() const { return _unknown; }  // keys CharSelect doesn't use

	private:
		std::array<std::optional<std::string>, static_cast<std::size_t>(Str::kCount)> _texts;
		std::vector<std::string>                                                     _unknown;
	};

	// The translation to show from now on (nullptr: English). Set once at
	// startup, before any text is shown.
	void Use(std::shared_ptr<const Translation> a_translation);

	// a_str in the game's language, or English.
	[[nodiscard]] std::string Get(Str a_str);
	// The same with its {0}, {1}... filled in from a_values.
	[[nodiscard]] std::string Get(Str a_str, std::initializer_list<std::string_view> a_values);

	// a_text with each {N} replaced by a_values[N]; any other brace text is
	// left as it is.
	[[nodiscard]] std::string Fill(std::string_view a_text, std::initializer_list<std::string_view> a_values);

	// The file's text for English(): what CharSelect_ENGLISH.txt holds.
	[[nodiscard]] std::vector<std::byte> EnglishFile();
}
