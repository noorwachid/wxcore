#pragma once

#include <atomic>
#include <type_traits>

namespace Wx {
	class RefObject {
	public:
		virtual ~RefObject() = default;

		int CountRef() const {
			return _refCount.load(std::memory_order_acquire);
		}

		void AddRef() const {
			_refCount.fetch_add(1, std::memory_order_relaxed);
		}

		int RemoveRef() const {
			return _refCount.fetch_sub(1, std::memory_order_acq_rel);
		}

	private:
		mutable std::atomic<int> _refCount = 1;
	};

	template <typename T>
	class Ref {
	public:
		Ref(): _ptr{nullptr} {
		}

		Ref(T* ptr): _ptr{ptr} {
			static_assert(std::is_base_of<RefObject, T>(), "invalid ref creation");
		}

		Ref(Ref const& other) {
			Retain(other._ptr);
		}

		template <typename D>
		Ref(Ref<D> const& derivedOther) {
			Retain(derivedOther.Ptr());
		}

		~Ref() {
			Release();
		}

		void operator=(Ref const& other) {
			if (_ptr == other._ptr) return;
			Release();
			Retain(other._ptr);
		}

		friend bool operator==(Ref const& a, Ref const& b) {
			return a._ptr == b._ptr;
		}

		friend bool operator==(Ref const& a, decltype(nullptr) ptr) {
			return a._ptr == ptr;
		}

		friend bool operator!=(Ref const& a, Ref const& b) {
			return a._ptr != b._ptr;
		}

		friend bool operator!=(Ref const& a, decltype(nullptr) ptr) {
			return a._ptr != ptr;
		}

		template <typename D>
		void operator=(Ref<D> const& derivedOther) {
			if (_ptr == derivedOther.Ptr()) return;
			Release();
			Retain(derivedOther.Ptr());
		}

		T* operator->() const {
			return _ptr;
		}

		T& operator*() const {
			return *_ptr;
		}

		T* Ptr() const {
			return _ptr;
		}

		explicit operator bool() const {
			return _ptr != nullptr;
		}

	private:
		void Retain(T* ptr) {
			_ptr = ptr;
			if (_ptr == nullptr) return;
			_ptr->AddRef();
		}

		void Release() {
			if (_ptr == nullptr) return;
			if (_ptr->RemoveRef() == 1) {
				delete _ptr;
				_ptr = nullptr;
			}
		}

	private:
		T* _ptr;
	};
}
