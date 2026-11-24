#pragma once

// Picks the translation of CharSelect's text for the game's language (see
// core/Strings.h).

namespace charselect::translations
{
	// Reads Interface\Translations\CharSelect_<sLanguage>.txt, loose or from
	// an archive, through the game's own file access. Without one, the text
	// stays English. At DataLoaded, before any of it is shown.
	void Load();
}
