#include "wx/core/Hash.hpp"

namespace wx {
	Uint32 getHash(Uint8 v) {
		return v;
	}

	Uint32 getHash(Uint16 v) {
		Uint16 x = v;
		x ^= x >> 7;
		x *= 0x9E37; // golden ratio-ish constant
		x ^= x >> 9;
		return x;
	}

	Uint32 getHash(Uint32 v) {
		 Uint32 h = v;

		 h ^= h >> 16;
		 h *= 0x85EBCA6B; // murmur hash3
		 h ^= h >> 13;
		 h *= 0xC2B2AE35;
		 h ^= h >> 16;

		return h;
	}

	Uint32 combineHash(Uint32 a, Uint32 b) {
		Uint32 h = a ^ (b + 0x9e3779b9u + (a << 6) + (a >> 2));

		h ^= h >> 16;
		h *= 0x85ebca6bu;
		h ^= h >> 13;
		h *= 0xc2b2ae35u;
		h ^= h >> 16;

		return h;
	}

	Uint32 getHash(Int8 v) {
		return getHash((Uint8) v);
	}

	Uint32 getHash(Int16 v) {
		return getHash((Uint16) v);
	}

	Uint32 getHash(Int32 v) {
		return getHash((Uint32) v);
	}
}
