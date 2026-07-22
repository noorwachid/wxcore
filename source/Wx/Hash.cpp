#include "Wx/Hash.h"

Uint32 hash(Uint8 v) {
	return v;
}

Uint32 hash(Uint16 v) {
	Uint16 x = v;
	x ^= x >> 7;
	x *= 0x9E37; // golden ratio-ish constant
	x ^= x >> 9;
	return x;
}

Uint32 hash(Uint32 v) {
	 Uint32 h = v;

	 h ^= h >> 16;
	 h *= 0x85EBCA6B; // murmur hash3
	 h ^= h >> 13;
	 h *= 0xC2B2AE35;
	 h ^= h >> 16;

	return h;
}

Uint32 hash(Int8 v) {
	return hash((Uint8) v);
}

Uint32 hash(Int16 v) {
	return hash((Uint16) v);
}

Uint32 hash(Int32 v) {
	return hash((Uint32) v);
}
