#pragma once

#include "WxCore/List.h"
#include "WxCore/Func.h"

namespace Wx {
	template <typename T>
	class InternalSortImpl {
	public:
		InternalSortImpl() = delete;

		static void Sort(List<T>& list, Func<int (T const& a, T const& b)> const& comp) {
			PartialSort(list, 0, list.Count() - 1, comp);
		}

		static void PartialSort(List<T>& list, int low, int high, Func<int (T const& a, T const& b)> const& comp) {
			if (low < high) {
				int pi = Partition(list, low, high, comp);

				PartialSort(list, low, pi - 1, comp);
				PartialSort(list, pi + 1, high, comp);
			}
		}

	private:
		static void Swap(T* a, T* b) {
			T t = static_cast<T&&>(*a);
			*a = static_cast<T&&>(*b);
			*b = static_cast<T&&>(t);
		}

		static int Partition(List<T>& list, int low, int high, Func<int (T const& a, T const& b)> const& comp) {
			T pivot = list[high];
			int i = (low - 1);

			for (int j = low; j < high; j++) {
				if (comp(list[j], pivot) < 0) {
					i++;
					Swap(&list[i], &list[j]);
				}
			}

			Swap(&list[i + 1], &list[high]);
			return i + 1;
		}
	};

	template <typename T>
	void Sort(List<T>& list, Func<int (T const& a, T const& b)> const& comp) {
		InternalSortImpl<T>::Sort(list, comp);
	}
}
