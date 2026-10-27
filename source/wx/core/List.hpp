#pragma once

#include "wx/core/Assert.hpp"
#include "wx/core/Span.hpp"
#include <cstring>
#include <initializer_list>
#include <new>

namespace wx {
	template <typename T>
	class List {
	public:
		List(): _items{nullptr}, _count{0}, _capacity{0} {
		}

		List(int count, T const* items) {
			_init(count, items);
		}

		List(std::initializer_list<T> const& items): _items{nullptr}, _count{0}, _capacity{0} {
			reserve(items.size());
			for (auto const& item: items) {
				append(item);
			}
		}

		List(List const& copy) {
			_init(copy._count, copy._items);
		}

		List(List&& copy) {
			_items = copy._items;
			_count = copy._count;
			_capacity = copy._capacity;
			copy._items = nullptr;
			copy._count = 0;
			copy._capacity = 0;
		}

		~List() {
			if (!_items) return;
			for (int i = 0; i < _count; i++) {
				_items[i].~T();
			}
			::operator delete(_items);
			_items = nullptr;
			_count = 0;
			_capacity = 0;
		}

		void operator=(List const& copy) {
			if (this == &copy) return;
			this->~List();
			new (this) List(copy);
		}

		void operator=(List&& copy) {
			if (this == &copy) return;
			this->~List();
			new (this) List(static_cast<List&&>(copy));
		}

		int find(T const& item) {
			for (int i = 0; i < _count; i++) {
				if (_items[i] == item) {
					return i;
				}
			}
			return -1;
		}

		void append(T const& item) {
			_ensureFit(1);
			new (_items + _count) T(item);
			_count++;
		}

		void append(T&& item) {
			_ensureFit(1);
			new (_items + _count) T(static_cast<T&&>(item));
			_count++;
		}

		void appendRange(List<T> const& list) {
			appendRangeEx(list.count(), list.ptr());
		}

		void appendRangeEx(int count, T const* items) {
			_ensureFit(count);
			for (int i = 0; i < count; i++) {
				new (_items + _count + i) T(items[i]);
			}
			_count += count;
		}

		void insert(int index, T const& item) {
			_ensureFit(1);
			memmove(
				&_items[index + 1],
				&_items[index],
				sizeof(T) * (_count - index)
			);
			new (_items + index) T(item);
			_count++;
		}

		void insert(int index, T&& item) {
			_ensureFit(1);
			memmove(
				&_items[index + 1],
				&_items[index],
				sizeof(T) * (_count - index)
			);
			new (_items + index) T(static_cast<T&&>(item));
			_count++;
		}

		void insertRange(int index, List<T> const& list) {
			insertRangeEx(index, list.count(), list.ptr());
		}

		void insertRangeEx(int index, int count, T const* items) {
			_ensureFit(count);
			memmove(
				&_items[index + count],
				&_items[index],
				sizeof(T) * (_count - index)
			);
			for (int i = 0; i < count; i++) {
				new (_items + index + i) T(items[i]);
			}
			_count += count;
		}


		void remove(int index) {
			// BOUNDS_CHECK(index, _count);
			_items[index].~T();
			memmove(
				&_items[index],
				&_items[index + 1],
				sizeof(T) * (_count - index - 1)
			);
			_count--;
		}

		void removeRange(int index, int count = -1) {
			// BOUNDS_CHECK(index, _count);
			if (count == -1) {
				count = _count - index;
			}
			for (int i = 0; i < count; i++) {
				_items[index + i].~T();
			}
			memmove(
				&_items[index],
				&_items[index + count],
				sizeof(T) * (_count - index - count)
			);
			_count -= count;
		}

		void removeFirst() {
			remove(0);
		}

		void removeLast() {
			remove(count() - 1);
		}

		void clear() {
			for (int i = 0; i < _count; i++) {
				_items[i].~T();
			}
			_count = 0;
		}

		void reserve(int capacity) {
			if (capacity <= _capacity) return;
			T* newItems = reinterpret_cast<T*>(::operator new(sizeof(T) * capacity));
			if (_items) {
				memcpy(newItems, _items, sizeof(T) * _count);
				::operator delete(_items);
			}
			_items = newItems;
			_capacity = capacity;
		}

		int count() const {
			return _count;
		}

		bool isEmpty() const {
			return _count == 0;
		}

		T* const ptr() const {
			return _items;
		}

		T const& getFirst() const {
			return _items[0];
		}

		T& getFirst() {
			return _items[0];
		}

		T const& getLast() const {
			return _items[_count - 1];
		}

		T& getLast() {
			return _items[_count - 1];
		}

		Span<T> toSpan() {
			return Span<T>(_count, _items);
		}

		T const& operator[](int index) const {
			// BOUNDS_CHECK(index, _count);
			return _items[index];
		}

		T& operator[](int index) {
			// BOUNDS_CHECK(index, _count);
			return _items[index];
		}

	private:
		void _ensureFit(int newItemCount) {
			int fit = _count + newItemCount;
			if (fit > _capacity) {
				reserve(fit > _capacity * 2 ? fit : _capacity * 2);
			}
		}

		void _init(int count, T const* items) {
			_items = (T*) ::operator new(sizeof(T) * count);
			_count = count;
			_capacity = count;
			for (int i = 0; i < count; i++) {
				new (_items + i) T(items[i]);
			}
		}

	private:
		T* _items;
		int _count;
		int _capacity;
	};
}
