#pragma once

#include "wx/core/Assert.hpp"
#include <cassert>

namespace wx {
	template <typename T>
	class Span {
	public:
		Span(): _count{0}, _items{nullptr} {
		}

		Span(int count, T const* pointer): _count{count}, _items{pointer} {
		}

		bool isEmpty() const {
			return _count == 0;
		}

		int count() const {
			return _count;
		}

		T const* ptr() const {
			return _items;
		}

		T const& operator[](int index) const {
			WX_BOUNDS_CHECK(index, _count);
			return _items[index];
		}

		Span slice(int offset, int count = -1) const {
			if (count == -1) {
				count = _count - offset;
			}

			return Span(count, _items + offset);
		}

		friend bool operator==(Span a, Span b) {
			if (a.count() != b.count()) return false;
			for (int i = 0; i < a.count(); i++) {
				if (a._items[i] != b._items[i]) return false;
			}
			return true;
		}

		friend bool operator!=(Span a, Span b) {
			return !(a == b);
		}

		T const& getFirst() const {
			return _items[0];
		}

		T const& getLast() const {
			return _items[_count - 1];
		}

	private:
		T const* _items;
		int _count;
	};
}
