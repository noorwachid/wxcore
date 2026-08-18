#pragma once

#include "wx/core/Numeric.hpp"

namespace wx {
	Uint32 getHash(Uint8 v);

	Uint32 getHash(Uint16 v);

	Uint32 getHash(Uint32 v);

	Uint32 combineHash(Uint32 a, Uint32 b);

	Uint32 getHash(Int8 v);

	Uint32 getHash(Int16 v);

	Uint32 getHash(Int32 v);
}
