#pragma once

#include "wx/core/String.hpp"
#include "wx/core/Numeric.hpp"

namespace wx::utf8 {
	String expand(Uint32 codepoint);

	Uint32 collapseEx(int count, Byte const* items, int index = 0);

	Uint32 collapse(String const& text, int index = 0);

	Uint32 collapseAdvanceEx(int count, Byte const* items, int& index);

	Uint32 collapseAdvance(String const& text, int& index);
}
