#pragma once

#include "WxCore/String.h"
#include "WxCore/Numeric.h"

namespace Wx::UTF8 {
	String Expand(Uint32 codepoint);

	Uint32 CollapseEx(int count, Byte const* items, int index = 0);

	Uint32 Collapse(String const& text, int index = 0);

	Uint32 CollapseAdvanceEx(int count, Byte const* items, int& index);

	Uint32 CollapseAdvance(String const& text, int& index);
}
