#pragma once

#include "WxCore/Assert.h"
#include "WxCore/Span.h"
#include <cstring>
#include <new>

namespace Wx {
	template <typename T>
	class List {
	public:
		List(): _items{nullptr}, _count{0}, _capacity{0} {
		}

		List(int count, T const* items) {
			Init(count, items);
		}

		List(List const& copy) {
			Init(copy._count, copy._items);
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

		int Find(T const& item) {
			for (int i = 0; i < _count; i++) {
				if (_items[i] == item) {
					return i;
				}
			}
			return -1;
		}

		void Append(T const& item) {
			EnsureFit(1);
			new (_items + _count) T(item);
			_count++;
		}

		void Append(T&& item) {
			EnsureFit(1);
			new (_items + _count) T(static_cast<T&&>(item));
			_count++;
		}

		void AppendRange(List<T> const& list) {
			AppendRangeEx(list.Count(), list.Ptr());
		}

		void AppendRangeEx(int count, T const* items) {
			EnsureFit(count);
			for (int i = 0; i < count; i++) {
				new (_items + _count + i) T(items[i]);
			}
			_count += count;
		}

		void Insert(int index, T const& item) {
			EnsureFit(1);
			memmove(
				&_items[index + 1],
				&_items[index],
				sizeof(T) * (_count - index)
			);
			new (_items + index) T(item);
			_count++;
		}

		void Insert(int index, T&& item) {
			EnsureFit(1);
			memmove(
				&_items[index + 1],
				&_items[index],
				sizeof(T) * (_count - index)
			);
			new (_items + index) T(static_cast<T&&>(item));
			_count++;
		}

		void InsertRange(int index, List<T> const& list) {
			InsertRangeEx(index, list.Count(), list.Ptr());
		}

		void InsertRangeEx(int index, int count, T const* items) {
			EnsureFit(count);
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


		void Remove(int index) {
			// BOUNDS_CHECK(index, _count);
			_items[index].~T();
			memmove(
				&_items[index],
				&_items[index + 1],
				sizeof(T) * (_count - index - 1)
			);
			_count--;
		}

		void RemoveRange(int index, int count = -1) {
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

		void RemoveFirst() {
			Remove(0);
		}

		void RemoveLast() {
			Remove(Count() - 1);
		}

		void Clear() {
			for (int i = 0; i < _count; i++) {
				_items[i].~T();
			}
			_count = 0;
		}

		void Reserve(int capacity) {
			if (capacity <= _capacity) return;
			T* newItems = reinterpret_cast<T*>(::operator new(sizeof(T) * capacity));
			if (_items) {
				memcpy(newItems, _items, sizeof(T) * _count);
				::operator delete(_items);
			}
			_items = newItems;
			_capacity = capacity;
		}

		int Count() const {
			return _count;
		}

		bool IsEmpty() const {
			return _count == 0;
		}

		T* const Ptr() const {
			return _items;
		}

		T const& GetFirst() const {
			return _items[0];
		}

		T& GetFirst() {
			return _items[0];
		}

		T const& GetLast() const {
			return _items[_count - 1];
		}

		T& GetLast() {
			return _items[_count - 1];
		}

		Span<T> ToSpan() {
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
		void EnsureFit(int newItemCount) {
			int fit = _count + newItemCount;
			if (fit > _capacity) {
				Reserve(fit > _capacity * 2 ? fit : _capacity * 2);
			}
		}

		void Init(int count, T const* items) {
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
