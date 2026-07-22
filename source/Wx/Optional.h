#pragma once

#include "Wx/Assert.h"
#include <new>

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
		_destroy();
		_isNull = other._isNull;
		if (!_isNull) {
			new (&_value) T(other._value);
		}
		return *this;
	}

	Optional& operator=(Optional&& other) {
		if (this == &other)
			return *this;
		_destroy();
		_isNull = other._isNull;
		if (!_isNull) {
			new (&_value) T(static_cast<T&&>(other._value));
		}
		return *this;
	}

	~Optional() {
		_destroy();
	}

	T const& get() const {
		ASSERT(!_isNull, "accessing invalid state");
		return _value;
	}

	T& get() {
		ASSERT(!_isNull, "accessing invalid state");
		return _value;
	}

	bool isNull() const {
		return _isNull;
	}

private:
	void _destroy() {
		if (!_isNull) {
			_value.~T();
		}
	}

	union {
		T _value;
	};
	bool _isNull;
};
