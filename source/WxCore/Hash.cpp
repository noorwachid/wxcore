#include "WxCore/Hash.h"

namespace Wx {
	Uint32 GetHash(Uint8 v) {
		return v;
	}

	Uint32 GetHash(Uint16 v) {
		Uint16 x = v;
		x ^= x >> 7;
		x *= 0x9E37; // golden ratio-ish constant
		x ^= x >> 9;
		return x;
	}

	Uint32 GetHash(Uint32 v) {
		 Uint32 h = v;

		 h ^= h >> 16;
		 h *= 0x85EBCA6B; // murmur hash3
		 h ^= h >> 13;
		 h *= 0xC2B2AE35;
		 h ^= h >> 16;

		return h;
	}

	Uint32 CombineHash(Uint32 a, Uint32 b) {
		Uint32 h = a ^ (b + 0x9e3779b9u + (a << 6) + (a >> 2));

		h ^= h >> 16;
		h *= 0x85ebca6bu;
		h ^= h >> 13;
		h *= 0xc2b2ae35u;
		h ^= h >> 16;

		return h;
	}

	Uint32 GetHash(Int8 v) {
		return GetHash((Uint8) v);
	}

	Uint32 GetHash(Int16 v) {
		return GetHash((Uint16) v);
	}

	Uint32 GetHash(Int32 v) {
		return GetHash((Uint32) v);
	}
}
