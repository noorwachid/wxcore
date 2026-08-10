#pragma once

#include "WxCore/Assert.h"
#include <new>

namespace Wx {
	template <typename T>
	class Optional {
	public:
		Optional(): _isNull(true) {
		}

		Optional(decltype(nullptr) v): _isNull(true) {
		}

		Optional(const T& value): _isNull(false) {
			new (&_value) T(value);
		}

		Optional(T&& value): _isNull(false) {
			new (&_value) T(static_cast<T&&>(value));
		}

		Optional(const Optional& other): _isNull(other._isNull) {
			if (!_isNull) {
				new (&_value) T(other._value);
			}
		}

		Optional(Optional&& other): _isNull(other._isNull) {
			if (!_isNull) {
				new (&_value) T(static_cast<T&&>(other._value));
			}
		}

		Optional& operator=(const Optional& other) {
			if (this == &other)
				return *this;
			Delete();
			_isNull = other._isNull;
			if (!_isNull) {
				new (&_value) T(other._value);
			}
			return *this;
		}

		Optional& operator=(Optional&& other) {
			if (this == &other)
				return *this;
			Delete();
			_isNull = other._isNull;
			if (!_isNull) {
				new (&_value) T(static_cast<T&&>(other._value));
			}
			return *this;
		}

		~Optional() {
			Delete();
		}

		T const& Get() const {
			WX_ASSERT(!_isNull, "accessing invalid state");
			return _value;
		}

		T& Get() {
			WX_ASSERT(!_isNull, "accessing invalid state");
			return _value;
		}

		bool IsNull() const {
			return _isNull;
		}

	private:
		void Delete() {
			if (!_isNull) {
				_value.~T();
			}
		}

		union {
			T _value;
		};
		bool _isNull;
	};
}
