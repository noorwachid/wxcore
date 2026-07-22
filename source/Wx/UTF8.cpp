#include "Wx/UTF8.h"
#include <cstdio>

namespace UTF8 {
	String expand(Uint32 codepoint) {
		Byte bytes[4];

		if (codepoint <= 0x7F) {
			// Single-byte character
			bytes[0] = static_cast<Byte>(codepoint);
			return String(1, bytes);
		} else if (codepoint <= 0x7FF) {
			// Two-byte character
			bytes[0] = static_cast<Byte>(0xC0 | ((codepoint >> 6) & 0x1F));
			bytes[1] = static_cast<Byte>(0x80 | (codepoint & 0x3F));
			return String(2, bytes);
		} else if (codepoint <= 0xFFFF) {
			// Three-byte character
			bytes[0] = static_cast<Byte>(0xE0 | ((codepoint >> 12) & 0x0F));
			bytes[1] = static_cast<Byte>(0x80 | ((codepoint >> 6) & 0x3F));
			bytes[2] = static_cast<Byte>(0x80 | (codepoint & 0x3F));
			return String(3, bytes);
		} else if (codepoint <= 0x10FFFF) {
			// Four-byte character
			bytes[0] = static_cast<Byte>(0xF0 | ((codepoint >> 18) & 0x07));
			bytes[1] = static_cast<Byte>(0x80 | ((codepoint >> 12) & 0x3F));
			bytes[2] = static_cast<Byte>(0x80 | ((codepoint >> 6) & 0x3F));
			bytes[3] = static_cast<Byte>(0x80 | (codepoint & 0x3F));
			return String(4, bytes);
		}

		return String();
	}

	Uint32 collapseEx(int count, Byte const* items, int index) {
		if ((items[index] & 0b10000000) == 0b00000000) {
			// Single-bytes
			return items[index];
		} else if ((items[index] & 0b11100000) == 0b11000000) {
			// Two-bytes
			return ((items[index] & 0b00011111) << 6) | (items[index + 1] & 0b00111111);
		} else if ((items[index] & 0b11110000) == 0b11100000) {
			// Three-bytes
			return ((items[index] & 0b00001111) << 12) | ((items[index + 1] & 0b00111111) << 6) | (items[index + 2] & 0b00111111);
		} else if ((items[index] & 0b11111000) == 0b11110000) {
			// Four-bytes
			return ((items[index] & 0b00000111) << 18) | ((items[index + 1] & 0b00111111) << 12) | ((items[index + 2] & 0b00111111) << 6) | (items[index + 3] & 0b00111111);
		}

		return 0;
	}

	Uint32 collapseAdvanceEx(int count, Byte const* items, int& indexRef) {
		int index = indexRef;
		if ((items[index] & 0b10000000) == 0b00000000) {
			// Single-bytes
			indexRef++;
			return items[index];
		} else if ((items[index] & 0b11100000) == 0b11000000) {
			// Two-bytes
			indexRef += 2;
			return ((items[index] & 0b00011111) << 6) | (items[index + 1] & 0b00111111);
		} else if ((items[index] & 0b11110000) == 0b11100000) {
			// Three-bytes
			indexRef += 3;
			return ((items[index] & 0b00001111) << 12) | ((items[index + 1] & 0b00111111) << 6) | (items[index + 2] & 0b00111111);
		} else if ((items[index] & 0b11111000) == 0b11110000) {
			// Four-bytes
			indexRef += 4;
			return ((items[index] & 0b00000111) << 18) | ((items[index + 1] & 0b00111111) << 12) | ((items[index + 2] & 0b00111111) << 6) | (items[index + 3] & 0b00111111);
		}

		indexRef++;
		return 0;
	}

	Uint32 collapse(String const& string, int index) {
		return collapseEx(string.count(), string.ptr(), index);
	}

	Uint32 collapseAdvance(String const& string, int& index) {
		return collapseAdvanceEx(string.count(), string.ptr(), index);
	}
}
