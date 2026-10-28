#pragma once

#include <atomic>
#include <type_traits>

namespace wx {
	class RefObject {
	public:
		virtual ~RefObject() = default;

		int countRef() const {
			return _refCount.load(std::memory_order_acquire);
		}

		void addRef() const {
			_refCount.fetch_add(1, std::memory_order_relaxed);
		}

		int removeRef() const {
			return _refCount.fetch_sub(1, std::memory_order_acq_rel);
		}

	private:
		mutable std::atomic<int> _refCount = 0;
	};

	template <typename T>
	class Ref {
	public:
		Ref(): _ptr{nullptr} {
		}

		Ref(T* ptr): _ptr{ptr} {
			_retain(ptr);
			static_assert(std::is_base_of<RefObject, T>(), "invalid ref creation");
		}

		Ref(Ref const& other) {
			_retain(other._ptr);
		}

		template <typename D>
		Ref(Ref<D> const& derivedOther) {
			_retain(derivedOther.ptr());
		}

		~Ref() {
			_release();
		}

		void operator=(Ref const& other) {
			if (_ptr == other._ptr) return;
			_release();
			_retain(other._ptr);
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
			if (_ptr == derivedOther.ptr()) return;
			_release();
			_retain(derivedOther.ptr());
		}

		T* operator->() const {
			return _ptr;
		}

		T& operator*() const {
			return *_ptr;
		}

		T* ptr() const {
			return _ptr;
		}

		explicit operator bool() const {
			return _ptr != nullptr;
		}

	private:
		void _retain(T* ptr) {
			_ptr = ptr;
			if (_ptr == nullptr) return;
			_ptr->addRef();
		}

		void _release() {
			if (_ptr == nullptr) return;
			if (_ptr->removeRef() == 1) {
				delete _ptr;
				_ptr = nullptr;
			}
		}

	private:
		T* _ptr;
	};
}
