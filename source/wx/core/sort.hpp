#pragma once

#include "wx/core/list.hpp"
#include "wx/core/func.hpp"

namespace wx {
	template <typename T>
	class InternalSortImpl {
	public:
		InternalSortImpl() = delete;

		static void sort(List<T>& list, Func<int (T const& a, T const& b)> const& comp) {
			partialSort(list, 0, list.count() - 1, comp);
		}

		static void partialSort(List<T>& list, int low, int high, Func<int (T const& a, T const& b)> const& comp) {
			if (low < high) {
				int pi = partition(list, low, high, comp);

				partialSort(list, low, pi - 1, comp);
				partialSort(list, pi + 1, high, comp);
			}
		}

	private:
		static void swap(T* a, T* b) {
			T t = static_cast<T&&>(*a);
			*a = static_cast<T&&>(*b);
			*b = static_cast<T&&>(t);
		}

		static int partition(List<T>& list, int low, int high, Func<int (T const& a, T const& b)> const& comp) {
			T pivot = list[high];
			int i = (low - 1);

			for (int j = low; j < high; j++) {
				if (comp(list[j], pivot) < 0) {
					i++;
					swap(&list[i], &list[j]);
				}
			}

			swap(&list[i + 1], &list[high]);
			return i + 1;
		}
	};

	template <typename T>
	void sort(List<T>& list, Func<int (T const& a, T const& b)> const& comp) {
		InternalSortImpl<T>::sort(list, comp);
	}
}
