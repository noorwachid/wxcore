#include "wx/core/String.hpp"
#include <cstring>

namespace wx {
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
		_copy(ccount(cliteral), (Byte const*) cliteral);
	}

	String::String(int count, Byte const* items) {
		_copy(count, items);
	}

	String::String(String const& other) {
		_copy(other.count(), other.ptr());
	}

	String::String(String&& other) {
		_move(static_cast<String&&>(other));
	}

	String::~String() {
		_delete();
	}

	void String::operator=(char const* cliteral) {
		_delete();
		_copy(ccount(cliteral), (Byte const*) cliteral);
	}

	void String::operator=(String const& other) {
		if (this == &other) return;
		_delete();
		_copy(other.count(), other.ptr());
	}

	void String::operator=(String&& other) {
		if (this == &other) return;
		_delete();
		_move(static_cast<String&&>(other));
	}

	bool operator==(String const& a, String const& b) {
		if (a.count() != b.count()) return false;
		Byte const* aptr = a.ptr();
		Byte const* bptr = b.ptr();
		for (int i = 0; i < a.count(); i++) {
			if (aptr[i] != bptr[i]) return false;
		}
		return true;
	}

	bool operator!=(String const& a, String const& b) {
		return !(a == b);
	}

	Byte String::operator[](int index) const {
		WX_BOUNDS_CHECK(index, count());
		return ptr()[index];
	}

	Byte& String::operator[](int index) {
		WX_BOUNDS_CHECK(index, count());
		return ptr()[index];
	}

	void String::append(char const* cliteral) {
		append(ccount(cliteral), (Byte const*) cliteral);
	}

	void String::append(String const& other) {
		append(other.count(), other.ptr());
	}

	void String::append(int cnt, Byte const* items) {
		int oldCnt = count();
		int oldCap = getCapacity();
		int fit = oldCnt + cnt;
		if (fit > oldCap) {
			reserve(fit > oldCap * 2 ? fit : oldCap * 2);
		}
		if (_isSmall()) {
			memcpy(_embedded + oldCnt, items, cnt);
			_tag += cnt;
			_embedded[_tag] = 0;
		} else {
			Byte* ptr = (Byte*)(uintptr_t) _getPayload();
			memcpy(ptr + oldCnt, items, cnt);
			_heap.count += cnt;
			ptr[_heap.count] = 0;
		}
	}

	void String::insert(int index, char const* cliteral) {
		insert(index, ccount(cliteral), (Byte const*) cliteral);
	}

	void String::insert(int index, String const& other) {
		insert(index, other.count(), other.ptr());
	}

	void String::insert(int index, int cnt, Byte const* items) {
		int oldCnt = count();
		int oldCap = getCapacity();
		int fit = oldCnt + cnt;
		if (fit > oldCap) {
			reserve(fit > oldCap * 2 ? fit : oldCap * 2);
		}
		if (_isSmall()) {
			memmove(
				&_embedded[index + cnt],
				&_embedded[index],
				(oldCnt - index)
			);
			for (int i = 0; i < cnt; i++) {
				_embedded[index + i] = items[i];
			}
			_tag += cnt;
			_embedded[_tag] = 0;
		} else {
			Byte* ptr = (Byte*)(uintptr_t) _getPayload();

			memmove(
				&ptr[index + cnt],
				&ptr[index],
				(oldCnt - index)
			);
			for (int i = 0; i < cnt; i++) {
				ptr[index + i] = items[i];
			}
			_heap.count += cnt;
			ptr[_heap.count] = 0;
		}
	}

	void String::remove(int index, int cnt) {
		// BOUNDS_CHECK(index, _count);
		int oldCnt = count();
		int oldCap = getCapacity();
		if (cnt == -1) {
			cnt = oldCnt - index;
		}
		if (_isSmall()) {
			memmove(
				&_embedded[index],
				&_embedded[index + cnt],
				(oldCnt - index - cnt)
			);
			_tag -= cnt;
			_embedded[_tag] = 0;
		} else {
			Byte* ptr = (Byte*)(uintptr_t) _getPayload();
			memmove(
				&ptr[index],
				&ptr[index + cnt],
				(oldCnt - index - cnt)
			);
			_heap.count -= cnt;
			ptr[_heap.count] = 0;
		}
	}

	void String::reserve(int capacity) {
		if (_isSmall()) {
			if (_embeddedCapacity > capacity) return;
			int oldCount = _getPayload();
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
		Byte* oldItems = (Byte*)(uintptr_t) _getPayload();
		Byte* newItems = (Byte*) ::operator new(sizeof(Byte) * (capacity + 1));
		if (oldCount) {
			memcpy(newItems, oldItems, oldCount);
			::operator delete(oldItems);
		}
		_tag = tagMask | (payloadMask & (Uint64)(uintptr_t) newItems);
		_heap.capacity = capacity;
		_heap.count = oldCount;
	}

	void String::clear() {
		if (_isSmall()) {
			_tag = 0;
			_embedded[_tag] = 0;
		} else {
			Byte* ptr = (Byte*)(uintptr_t) _getPayload();
			_heap.count = 0;
			ptr[_heap.count] = 0;
		}
	}

	int String::getCapacity() const {
		return _isSmall() ? _embeddedCapacity : _heap.capacity;
	}

	int String::count() const {
		return _isSmall() ? _getPayload() : _heap.count;
	}

	bool String::isEmpty() const {
		return count() == 0;
	}

	bool String::startsWith(String const& prefix, bool ignoreCase) const {
		return startsWithEx(prefix.count(), prefix.ptr(), ignoreCase);
	}

	bool String::startsWith(char const* prefix, bool ignoreCase) const {
		return startsWithEx(strlen(prefix), (Byte const*) prefix, ignoreCase);
	}

	bool String::startsWithEx(int itemsCount, Byte const* items, bool ignoreCase) const {
		if (itemsCount > count()) return false;
		Byte const* sPtr = ptr();
		for (int i = 0; i < itemsCount; i++) {
			if (Norm(sPtr[i], ignoreCase) != Norm(items[i], ignoreCase)) return false;
		}
		return true;
	}

	bool String::endsWith(char const* suffix, bool ignoreCase) const {
		return endsWithEx(strlen(suffix), (Byte const*) suffix, ignoreCase);
	}

	bool String::endsWith(String const& suffix, bool ignoreCase) const {
		return endsWithEx(suffix.count(), suffix.ptr(), ignoreCase);
	}

	bool String::endsWithEx(int itemsCount, Byte const* items, bool ignoreCase) const {
		int sCount = count();
		if (itemsCount > sCount) return false;
		int offset = sCount - itemsCount;
		Byte const* sPtr = ptr();
		for (int i = 0; i < itemsCount; i++) {
			if (Norm(sPtr[offset + i], ignoreCase) != Norm(items[i], ignoreCase)) return false;
		}
		return true;
	}

	bool String::contains(String const& other, bool ignoreCase) const {
		return containsEx(other.count(), other.ptr(), ignoreCase);
	}

	bool String::contains(char const* other, bool ignoreCase) const {
		return containsEx(strlen(other), (Byte const*)other, ignoreCase);
	}

	bool String::containsEx(int patternCount, Byte const* pattern, bool ignoreCase) const {
		const int textCount = count();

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

	bool String::equals(String const& query, bool ignoreCase) const {
		return equalsEx(query.count(), query.ptr(), ignoreCase);
	}

	bool String::equals(char const* query, bool ignoreCase) const {
		return equalsEx(strlen(query), (Byte const*) query, ignoreCase);
	}

	bool String::equalsEx(int itemsCount, Byte const* items, bool ignoreCase) const {
		if (count() != itemsCount) return false;
		Byte const* aptr = ptr();
		Byte const* bptr = items;
		for (int i = 0; i < itemsCount; i++) {
			if (Norm(aptr[i], ignoreCase) != Norm(bptr[i], ignoreCase)) return false;
		}
		return true;
	}

	int String::compare(String const& other) const {
		int minCount = count() < other.count() ? count() : other.count();

		for (int i = 0; i < minCount; ++i) {
			if ((*this)[i] < other[i])
				return -1;

			if ((*this)[i] > other[i])
				return 1;
		}

		if (count() < other.count())
			return -1;

		if (count() > other.count())
			return 1;

		return 0;
	}

	Byte* String::ptr() const {
		return _isSmall() ? (Byte*)_embedded : (Byte*)(uintptr_t) _getPayload();
	}

	char const* String::cptr() const {
		return (char const*) ptr();
	}

	int String::ccount(char const* cliteral) {
		char const* it = cliteral;
		while (*it) it++;
		return it - cliteral;
	}

	bool String::_isSmall() const {
		return (_tag & tagMask) == 0;
	}

	Uint64 String::_getPayload() const {
		return _tag & payloadMask;
	}

	void String::_copy(int count, Byte const* items) {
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

	void String::_move(String&& other) {
		_tag = other._tag;
		memcpy(_embedded, other._embedded, sizeof(_embedded));
		other._tag = 0;
		other._embedded[0] = 0;
	}

	void String::_delete() {
		Uint64 payload = _getPayload();
		if (!_isSmall() && payload != 0) {
			::operator delete((void*)(uintptr_t)payload);
			_tag = 0;
			_embedded[0] = 0;
		}
	}

	Uint32 getHash(int count, Byte const* ptr) {
		Uint32 hash = 2166136261u; // FNV offset basis
		for (int i = 0; i < count; ++i) {
			hash ^= ptr[i];
			hash *= 16777619u; // FNV prime
		}
		return hash;
	}

	Uint32 getHash(String const& value) {
		return getHash(value.count(), value.ptr());
	}

	Uint32 getHash(char const* cliteral) {
		Uint32 hash = 2166136261u; // FNV offset basis
		while (*cliteral) {
			hash ^= *cliteral;
			hash *= 16777619u; // FNV prime
			cliteral++;
		}
		return hash;
	}
}
