// Tests for CharSelect's text and reading translations in the game's format.

#include "core/Strings.h"
#include "core/UiRules.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <set>

using namespace charselect::strings;
using Catch::Matchers::ContainsSubstring;

namespace
{
	// A file in the game's format: UCS-2 LE, a BOM unless a_bom is false.
	std::vector<std::byte> File(std::u16string_view a_text, bool a_bom = true)
	{
		std::vector<std::byte> out;
		if (a_bom) {
			out = { std::byte{ 0xFF }, std::byte{ 0xFE } };
		}
		for (const char16_t c : a_text) {
			out.push_back(static_cast<std::byte>(c & 0xFF));
			out.push_back(static_cast<std::byte>(c >> 8));
		}
		return out;
	}

	Translation Parsed(std::u16string_view a_text)
	{
		std::string error;
		auto        out = Translation::Parse(File(a_text), error);
		REQUIRE(out);
		CHECK(error.empty());
		return *out;
	}

	// Puts the English text back when a test that switched language ends.
	struct UseFor
	{
		explicit UseFor(Translation a_translation) { Use(std::make_shared<const Translation>(std::move(a_translation))); }
		~UseFor() { Use(nullptr); }
		UseFor(const UseFor&) = delete;
		UseFor& operator=(const UseFor&) = delete;
	};
}

TEST_CASE("Every string has a CharSelect key and one line of text", "[strings]")
{
	std::set<std::string_view> keys;
	for (const auto& entry : English()) {
		INFO(entry.key);
		CHECK(entry.key.starts_with("$CharSelect_"));
		CHECK(keys.insert(entry.key).second);
		CHECK_FALSE(entry.english.empty());
		CHECK(entry.english.find_first_of("\t\r\n") == std::string_view::npos);
	}
	CHECK(keys.size() == static_cast<std::size_t>(Str::kCount));
}

TEST_CASE("The shipped English file is the built-in text", "[strings]")
{
	// Translators start from this file. If this fails after changing the text
	// in Strings.cpp, write EnglishFile() to it again.
	const auto    path = std::filesystem::path(CHARSELECT_SOURCE_DIR) / "dist-files" / "Interface" / "Translations" / "CharSelect_ENGLISH.txt";
	std::ifstream in(path, std::ios::binary);
	REQUIRE(in);
	const std::vector<char> bytes{ std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
	const auto              expected = EnglishFile();
	REQUIRE(bytes.size() == expected.size());
	CHECK(std::equal(bytes.begin(), bytes.end(), expected.begin(), [](char a, std::byte b) { return static_cast<std::byte>(a) == b; }));
}

TEST_CASE("Every shipped translation is whole, with the English text's places", "[strings]")
{
	// {0}, {1}... sorted: a translation may reorder them, not drop or add any.
	const auto places = [](std::string_view a_text) {
		std::vector<std::string> out;
		for (std::size_t open = a_text.find('{'); open != std::string_view::npos; open = a_text.find('{', open + 1)) {
			const auto close = a_text.find('}', open);
			if (close != std::string_view::npos) {
				out.emplace_back(a_text.substr(open, close - open + 1));
			}
		}
		std::ranges::sort(out);
		return out;
	};

	std::size_t files = 0;
	for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::path(CHARSELECT_SOURCE_DIR) / "dist-files" / "Interface" / "Translations")) {
		INFO(entry.path().filename().string());
		CHECK(entry.path().filename().string().starts_with("CharSelect_"));
		std::ifstream     in(entry.path(), std::ios::binary);
		const std::string bytes{ std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
		std::string       error;
		const auto translation = Translation::Parse(std::span(reinterpret_cast<const std::byte*>(bytes.data()), bytes.size()), error);
		REQUIRE(translation);
		CHECK(translation->Found() == English().size());
		CHECK(translation->Unknown().empty());
		for (const auto& string : English()) {
			INFO(string.key);
			const auto text = translation->Find(string.str);
			REQUIRE(text);
			CHECK_FALSE(text->empty());
			CHECK(places(*text) == places(string.english));
		}
		++files;
	}
	CHECK(files == 9);  // English and the eight languages the game ships in
}

TEST_CASE("The English file reads back as the built-in text", "[strings]")
{
	std::string error;
	const auto  file = EnglishFile();
	const auto  english = Translation::Parse(file, error);
	REQUIRE(english);
	CHECK(english->Found() == English().size());
	CHECK(english->Unknown().empty());
	for (const auto& entry : English()) {
		INFO(entry.key);
		CHECK(english->Find(entry.str) == entry.english);
	}
}

TEST_CASE("Translation files are read as the game reads them", "[strings]")
{
	SECTION("lines with CRLF or LF")
	{
		const auto t = Parsed(u"$CharSelect_NewGame\tNOUVELLE PARTIE\r\n$CharSelect_Quit\tQUITTER\n");
		CHECK(t.Find(Str::kNewGame) == "NOUVELLE PARTIE");
		CHECK(t.Find(Str::kQuit) == "QUITTER");
		CHECK(t.Found() == 2);
	}
	SECTION("the last line without a line end")
	{
		CHECK(Parsed(u"$CharSelect_Quit\tQUITTER").Find(Str::kQuit) == "QUITTER");
	}
	SECTION("accents and other scripts become UTF-8")
	{
		const auto t = Parsed(u"$CharSelect_Load\tCHARGER É\r\n$CharSelect_Quit\tВЫХОД\r\n$CharSelect_Enter\t入る \U0001F600\r\n");
		CHECK(t.Find(Str::kLoad) == "CHARGER \xC3\x89");
		CHECK(t.Find(Str::kQuit) == "\xD0\x92\xD0\xAB\xD0\xA5\xD0\x9E\xD0\x94");
		CHECK(t.Find(Str::kEnter) == "\xE5\x85\xA5\xE3\x82\x8B \xF0\x9F\x98\x80");
	}
	SECTION("the text is what follows the last tab; extra tabs or spaces before it are fine")
	{
		CHECK(Parsed(u"$CharSelect_Quit\t\tQUITTER\r\n").Find(Str::kQuit) == "QUITTER");
		CHECK(Parsed(u"$CharSelect_Quit \tQUITTER\r\n").Find(Str::kQuit) == "QUITTER");
	}
	SECTION("other lines are skipped")
	{
		const auto t = Parsed(u"; a note\r\nCharSelect_Quit\tno dollar\r\n$CharSelect_Load no tab\r\n\r\n$\tno key\r\n$CharSelect_Quit\tQUITTER\r\n");
		CHECK(t.Found() == 1);
		CHECK(t.Find(Str::kQuit) == "QUITTER");
	}
	SECTION("keys CharSelect doesn't use are listed")
	{
		const auto t = Parsed(u"$CharSelect_Gone\tx\r\n$SkyUI_Thing\ty\r\n$CharSelect_Quit\tQUITTER\r\n");
		CHECK(t.Found() == 1);
		REQUIRE(t.Unknown().size() == 2);
		CHECK(t.Unknown()[0] == "$CharSelect_Gone");
	}
	SECTION("an emptied line stays English")
	{
		const auto t = Parsed(u"$CharSelect_Quit\t\r\n$CharSelect_Load\tCHARGER\r\n");
		CHECK_FALSE(t.Find(Str::kQuit));
		CHECK(t.Find(Str::kLoad) == "CHARGER");
		CHECK(t.Found() == 1);
	}
	SECTION("an empty file has nothing")
	{
		CHECK(Parsed(u"").Found() == 0);
	}
}

TEST_CASE("A translation file must be UCS-2 LE with a BOM", "[strings]")
{
	std::string error;
	CHECK_FALSE(Translation::Parse(File(u"$CharSelect_Quit\tQUITTER", false), error));
	CHECK_THAT(error, ContainsSubstring("BOM"));

	error.clear();
	const std::string utf8 = "\xEF\xBB\xBF$CharSelect_Quit\tQUITTER";
	const auto*       bytes = reinterpret_cast<const std::byte*>(utf8.data());
	CHECK_FALSE(Translation::Parse(std::span(bytes, utf8.size()), error));
	CHECK_FALSE(error.empty());

	error.clear();
	CHECK_FALSE(Translation::Parse({}, error));
	CHECK_FALSE(error.empty());
}

TEST_CASE("Text is translated where the file has it, English elsewhere", "[strings]")
{
	CHECK(Get(Str::kQuit) == "QUIT");
	{
		UseFor french(Parsed(u"$CharSelect_Quit\tQUITTER\r\n$CharSelect_LevelRace\t{1} de niveau {0}\r\n"));
		CHECK(Get(Str::kQuit) == "QUITTER");
		CHECK(Get(Str::kLoad) == "LOAD");
		CHECK(Get(Str::kLevelRace, { "12", "Nordique" }) == "Nordique de niveau 12");
	}
	CHECK(Get(Str::kQuit) == "QUIT");
}

TEST_CASE("Fill puts values in their places", "[strings]")
{
	CHECK(Fill("Level {0} {1}", { "5", "Nord" }) == "Level 5 Nord");
	CHECK(Fill("{1} {0} {1}", { "a", "b" }) == "b a b");
	CHECK(Fill("no places", { "a" }) == "no places");
	CHECK(Fill("{2} is missing", { "a" }) == "{2} is missing");
	CHECK(Fill("{x} {} {0", { "a" }) == "{x} {} {0");
	CHECK(Fill("{{0}}", { "a" }) == "{a}");
	CHECK(Fill("", {}).empty());
}

TEST_CASE("Dates follow the translation", "[strings]")
{
	UseFor french(Parsed(u"$CharSelect_Oct\toct.\r\n$CharSelect_Date\t{0} {1} {2}\r\n"));
	CHECK(charselect::ui::FriendlyDate("2026-10-13 20:48:15") == "13 oct. 2026");
	CHECK(charselect::ui::FriendlyDate("2026-11-02 08:00:00") == "2 Nov 2026");  // no translation for it: English
}
