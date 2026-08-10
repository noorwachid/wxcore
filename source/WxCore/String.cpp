#include "WxCore/String.h"
#include <cstring>

namespace Wx {
	constexpr Uint64 tagMask = (Uint64)1 << 63;
	constexpr Uint64 payloadMask = ~tagMask;

	static Byte Norm(Byte b, bool ignoreCase) {
		return (ignoreCase && b >= 'A' && b <= 'Z') ? b | 0x20 : b;
	}

	String::String() {
		_tag = 0;
		_embedded[0] = 0;
	}

	String::String(char const* cliteral) {
		Copy(CCount(cliteral), (Byte const*) cliteral);
	}

	String::String(int count, Byte const* items) {
		Copy(count, items);
	}

	String::String(String const& other) {
		Copy(other.Count(), other.Ptr());
	}

	String::String(String&& other) {
		Move(static_cast<String&&>(other));
	}

	String::~String() {
		Delete();
	}

	void String::operator=(char const* cliteral) {
		Delete();
		Copy(CCount(cliteral), (Byte const*) cliteral);
	}

	void String::operator=(String const& other) {
		if (this == &other) return;
		Delete();
		Copy(other.Count(), other.Ptr());
	}

	void String::operator=(String&& other) {
		if (this == &other) return;
		Delete();
		Move(static_cast<String&&>(other));
	}

	bool operator==(String const& a, String const& b) {
		if (a.Count() != b.Count()) return false;
		Byte const* aptr = a.Ptr();
		Byte const* bptr = b.Ptr();
		for (int i = 0; i < a.Count(); i++) {
			if (aptr[i] != bptr[i]) return false;
		}
		return true;
	}

	bool operator!=(String const& a, String const& b) {
		return !(a == b);
	}

	Byte String::operator[](int index) const {
		WX_BOUNDS_CHECK(index, Count());
		return Ptr()[index];
	}

	Byte& String::operator[](int index) {
		WX_BOUNDS_CHECK(index, Count());
		return Ptr()[index];
	}

	void String::Append(char const* cliteral) {
		Append(CCount(cliteral), (Byte const*) cliteral);
	}

	void String::Append(String const& other) {
		Append(other.Count(), other.Ptr());
	}

	void String::Append(int cnt, Byte const* items) {
		int oldCnt = Count();
		int oldCap = GetCapacity();
		int fit = oldCnt + cnt;
		if (fit > oldCap) {
			Reserve(fit > oldCap * 2 ? fit : oldCap * 2);
		}
		if (IsSmall()) {
			memcpy(_embedded + oldCnt, items, cnt);
			_tag += cnt;
			_embedded[_tag] = 0;
		} else {
			Byte* ptr = (Byte*)(uintptr_t) GetPayload();
			memcpy(ptr + oldCnt, items, cnt);
			_heap.count += cnt;
			ptr[_heap.count] = 0;
		}
	}

	void String::Reserve(int capacity) {
		if (IsSmall()) {
			if (_embeddedCapacity > capacity) return;
			int oldCount = GetPayload();
			Byte* newItems = (Byte*) ::operator new(sizeof(Byte) * (capacity + 1));
			if (oldCount) {
				memcpy(newItems, _embedded, oldCount);
			}
			_tag = tagMask | (payloadMask & (Uint64)(uintptr_t) newItems);
			_heap.capacity = capacity;
			_heap.count = oldCount;
			return;
		}

		if (_heap.capacity > capacity) return;
		int oldCount = _heap.count;
		Byte* oldItems = (Byte*)(uintptr_t) GetPayload();
		Byte* newItems = (Byte*) ::operator new(sizeof(Byte) * (capacity + 1));
		if (oldCount) {
			memcpy(newItems, oldItems, oldCount);
			::operator delete(oldItems);
		}
		_tag = tagMask | (payloadMask & (Uint64)(uintptr_t) newItems);
		_heap.capacity = capacity;
		_heap.count = oldCount;
	}

	int String::GetCapacity() const {
		return IsSmall() ? _embeddedCapacity : _heap.capacity;
	}

	int String::Count() const {
		return IsSmall() ? GetPayload() : _heap.count;
	}

	bool String::IsEmpty() const {
		return Count() == 0;
	}

	bool String::StartsWith(String const& prefix, bool ignoreCase) const {
		return StartsWithEx(prefix.Count(), prefix.Ptr(), ignoreCase);
	}

	bool String::StartsWith(char const* prefix, bool ignoreCase) const {
		return StartsWithEx(strlen(prefix), (Byte const*) prefix, ignoreCase);
	}

	bool String::StartsWithEx(int itemsCount, Byte const* items, bool ignoreCase) const {
		if (itemsCount > Count()) return false;
		Byte const* sPtr = Ptr();
		for (int i = 0; i < itemsCount; i++) {
			if (Norm(sPtr[i], ignoreCase) != Norm(items[i], ignoreCase)) return false;
		}
		return true;
	}

	bool String::EndsWith(char const* suffix, bool ignoreCase) const {
		return EndsWithEx(strlen(suffix), (Byte const*) suffix, ignoreCase);
	}

	bool String::EndsWith(String const& suffix, bool ignoreCase) const {
		return EndsWithEx(suffix.Count(), suffix.Ptr(), ignoreCase);
	}

	bool String::EndsWithEx(int itemsCount, Byte const* items, bool ignoreCase) const {
		int sCount = Count();
		if (itemsCount > sCount) return false;
		int offset = sCount - itemsCount;
		Byte const* sPtr = Ptr();
		for (int i = 0; i < itemsCount; i++) {
			if (Norm(sPtr[offset + i], ignoreCase) != Norm(items[i], ignoreCase)) return false;
		}
		return true;
	}

	bool String::Contains(String const& other, bool ignoreCase) const {
		return ContainsEx(other.Count(), other.Ptr(), ignoreCase);
	}

	bool String::Contains(char const* other, bool ignoreCase) const {
		return ContainsEx(strlen(other), (Byte const*)other, ignoreCase);
	}

	bool String::ContainsEx(int patternCount, Byte const* pattern, bool ignoreCase) const {
		const int textCount = Count();

		if (patternCount == 0)
			return true;

		if (patternCount > textCount)
			return false;

		// Build LPS (Longest Prefix Suffix) table.
		int* lps = new int[patternCount];

		lps[0] = 0;

		for (int i = 1, len = 0; i < patternCount;) {
			if (Norm(pattern[i], ignoreCase) == Norm(pattern[len], ignoreCase)) {
				lps[i++] = ++len;
			} else if (len != 0) {
				len = lps[len - 1];
			} else {
				lps[i++] = 0;
			}
		}

		// KMP search.
		int textIndex = 0;
		int patternIndex = 0;

		while (textIndex < textCount) {
			if (Norm((*this)[textIndex], ignoreCase) == Norm(pattern[patternIndex], ignoreCase)) {
				++textIndex;
				++patternIndex;

				if (patternIndex == patternCount) {
					delete[] lps;
					return true;
				}
			} else if (patternIndex != 0) {
				patternIndex = lps[patternIndex - 1];
			} else {
				++textIndex;
			}
		}

		delete[] lps;
		return false;
	}

	bool String::Equals(String const& query, bool ignoreCase) const {
		return EqualsEx(query.Count(), query.Ptr(), ignoreCase);
	}

	bool String::Equals(char const* query, bool ignoreCase) const {
		return EqualsEx(strlen(query), (Byte const*) query, ignoreCase);
	}

	bool String::EqualsEx(int itemsCount, Byte const* items, bool ignoreCase) const {
		if (Count() != itemsCount) return false;
		Byte const* aptr = Ptr();
		Byte const* bptr = items;
		for (int i = 0; i < itemsCount; i++) {
			if (Norm(aptr[i], ignoreCase) != Norm(bptr[i], ignoreCase)) return false;
		}
		return true;
	}

	int String::Compare(String const& other) const {
		int minCount = Count() < other.Count() ? Count() : other.Count();

		for (int i = 0; i < minCount; ++i) {
			if ((*this)[i] < other[i])
				return -1;

			if ((*this)[i] > other[i])
				return 1;
		}

		if (Count() < other.Count())
			return -1;

		if (Count() > other.Count())
			return 1;

		return 0;
	}

	Byte* String::Ptr() const {
		return IsSmall() ? (Byte*)_embedded : (Byte*)(uintptr_t) GetPayload();
	}

	char const* String::CPtr() const {
		return (char const*) Ptr();
	}

	int String::CCount(char const* cliteral) {
		char const* it = cliteral;
		while (*it) it++;
		return it - cliteral;
	}

	bool String::IsSmall() const {
		return (_tag & tagMask) == 0;
	}

	Uint64 String::GetPayload() const {
		return _tag & payloadMask;
	}

	void String::Copy(int count, Byte const* items) {
		if (_embeddedCapacity > count) {
			_tag = payloadMask & count;
			memcpy(_embedded, items, count);
			_embedded[count] = 0;
			return;
		}
		Byte* ptr = (Byte*) ::operator new(sizeof(Byte) * (count + 1));
		memcpy(ptr, items, count);
		ptr[count] = 0;
		_tag = tagMask | (payloadMask & (Uint64)(uintptr_t) ptr);
		_heap.count = count;
		_heap.capacity = count;
	}

	void String::Move(String&& other) {
		_tag = other._tag;
		memcpy(_embedded, other._embedded, sizeof(_embedded));
		other._tag = 0;
		other._embedded[0] = 0;
	}

	void String::Delete() {
		Uint64 payload = GetPayload();
		if (!IsSmall() && payload != 0) {
			::operator delete((void*)(uintptr_t)payload);
			_tag = 0;
			_embedded[0] = 0;
		}
	}

	Uint32 hashEx(int count, Byte const* ptr) {
		Uint32 hash = 2166136261u; // FNV offset basis
		for (int i = 0; i < count; ++i) {
			hash ^= ptr[i];
			hash *= 16777619u; // FNV prime
		}
		return hash;
	}

	Uint32 GetHash(String const& value) {
		Byte const* ptr = value.Ptr();
		int count = value.Count();
		Uint32 hash = 2166136261u; // FNV offset basis
		for (int i = 0; i < count; ++i) {
			hash ^= ptr[i];
			hash *= 16777619u; // FNV prime
		}
		return hash;
	}

	Uint32 GetHash(char const* cliteral) {
		Uint32 hash = 2166136261u; // FNV offset basis
		while (*cliteral) {
			hash ^= *cliteral;
			hash *= 16777619u; // FNV prime
			cliteral++;
		}
		return hash;
	}
}
