#pragma once

#include "WxCore/Assert.h"
#include <cassert>

namespace Wx {
	template <typename T>
	class Span {
	public:
		Span(): _count{0}, _items{nullptr} {
		}

		Span(int count, T const* pointer): _count{count}, _items{pointer} {
		}

		bool IsEmpty() const {
			return _count == 0;
		}

		int Count() const {
			return _count;
		}

		T const* Ptr() const {
			return _items;
		}

		T const& operator[](int index) const {
			WX_BOUNDS_CHECK(index, _count);
			return _items[index];
		}

		Span Slice(int offset, int count = -1) const {
			if (count == -1) {
				count = _count - offset;
			}

			return Span(count, _items + offset);
		}

		friend bool operator==(Span a, Span b) {
			if (a.Count() != b.Count()) return false;
			for (int i = 0; i < a.Count(); i++) {
				if (a._items[i] != b._items[i]) return false;
			}
			return true;
		}

		friend bool operator!=(Span a, Span b) {
			return !(a == b);
		}

		T const& GetFirst() const {
			return _items[0];
		}

		T const& GetLast() const {
			return _items[_count - 1];
		}

	private:
		T const* _items;
		int _count;
	};
}
