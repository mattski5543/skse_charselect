#pragma once

// Parsing for CharSelect.ini, free of the game so it can be unit tested.
// config::Load (Config.cpp) reads the file and logs what this reports.

#include <cstddef>
#include <cstdint>
#include <istream>
#include <string>
#include <vector>

namespace charselect::config
{
	struct Settings
	{
		// [General]
		bool          replaceMainMenu{ true };  // show the select screen instead of the vanilla main menu
		bool          replaceAtStartup{ true };  // also on the main menu the game starts on (0: only coming back from a game)
		bool          lobbyOnLoad{ false };      // the main menu's Load button opens the select screen
		std::uint32_t lobbyHotkey{ 0x41 };      // F7: enter the lobby from the vanilla main menu
		bool          debugLog{ false };        // detailed CharSelect.log for reporting a problem
		bool          keepCharacterAfterRaceMenu{ true };  // RaceMenu during play doesn't start a new character (CharacterId.h)
		std::string   textLanguage;  // CharSelect's own text in this language ("FRENCH"); empty: the game's (sLanguage)
		int           gamepadButtons{ 0 };  // legend buttons for a gamepad: 0 the controller's own, 1 Xbox, 2 PlayStation

		// [Lobby]
		std::string lobbyCell{ "WhiterunBanneredMare" };  // one cell, or several separated by commas (see LobbyCells)
		std::string fallbackCell{ "qasmoke" };
		std::size_t maxCharacters{ 5 };
		// Worn by the hooded figure standing in for a character whose look
		// isn't captured yet ("0x<local>|<plugin>", equipped in order): the
		// black warlock hood, robes and boots. A standalone hood, because
		// mods change combined ones: WACCF takes the hood off Hooded Monk
		// Robes.
		std::vector<std::string> standInOutfit{ "0x000C5D10|Skyrim.esm", "0x000C5D11|Skyrim.esm", "0x000C5D12|Skyrim.esm" };
		// Characters are dressed without helmets, hoods and circlets, unless
		// their own outfit (the layout editor's HEADWEAR) says otherwise.
		bool hideHeadwear{ false };
	};

	// What parsing found worth logging, ready to log as is.
	struct ParseLog
	{
		std::vector<std::string> warnings;
	};

	// Applies the INI's keys on top of a_settings. Sections and keys are
	// case-insensitive; ';' and '#' start a comment anywhere on a line.
	void Parse(std::istream& a_in, Settings& a_settings, ParseLog& a_log);

	// sLobbyCell as a list: one cell, or several separated by commas, of
	// which the lobby picks one at random each time it opens. Never empty:
	// the default location if the setting names none.
	[[nodiscard]] std::vector<std::string> LobbyCells(const Settings& a_settings);
}
