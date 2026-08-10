#pragma once

#include "WxCore/Numeric.h"

namespace Wx {
	Uint32 GetHash(Uint8 v);

	Uint32 GetHash(Uint16 v);

	Uint32 GetHash(Uint32 v);

	Uint32 CombineHash(Uint32 a, Uint32 b);

	Uint32 GetHash(Int8 v);

	Uint32 GetHash(Int16 v);

	Uint32 GetHash(Int32 v);
}
