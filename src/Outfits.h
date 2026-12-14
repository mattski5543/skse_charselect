#pragma once

// Each character's outfit file, Documents\...\SKSE\CharSelect\Outfits\<ID>.json:
// what they wear in the lobby, chosen in the layout editor. The format and
// how a character is dressed from it live in core/Outfit.h.

#include "core/Outfit.h"

namespace charselect::outfits
{
	// The character's outfit; nothing chosen if there's no file, or it
	// can't be read (logged).
	[[nodiscard]] outfit::Outfit Read(std::uint32_t a_characterId);

	// Writes it, or removes the file when nothing is chosen. False if that
	// failed (logged): the file is as it was.
	bool Write(std::uint32_t a_characterId, const outfit::Outfit& a_outfit);
}
