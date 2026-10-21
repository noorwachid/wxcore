#pragma once

#include "wx/core/Assert.hpp"
#include <new>

namespace wx {
	template <typename T, typename E>
	class Result {
	public:
		Result(): _isError(true) {
		}

		Result(E const& error): _isError(true) {
			new (&_error) E(error);
		}

		Result(const T& value): _isError(false) {
			new (&_value) T(value);
		}

		Result(E&& error): _isError(true) {
			new (&_error) T(static_cast<T&&>(error));
		}

		Result(T&& value): _isError(false) {
			new (&_value) T(static_cast<T&&>(value));
		}

		Result(const Result& other): _isError(other._isError) {
			if (!_isError) {
				new (&_value) T(other._value);
			}
		}

		Result(Result&& other): _isError(other._isError) {
			if (!_isError) {
				new (&_value) T(static_cast<T&&>(other._value));
			}
		}

		Result& operator=(const Result& other) {
			if (this == &other)
				return *this;
			_delete();
			_isError = other._isError;
			if (!_isError) {
				new (&_value) T(other._value);
			}
			return *this;
		}

		Result& operator=(Result&& other) {
			if (this == &other)
				return *this;
			_delete();
			_isError = other._isError;
			if (!_isError) {
				new (&_value) T(static_cast<T&&>(other._value));
			}
			return *this;
		}

		~Result() {
			_delete();
		}

		T const& get() const {
			WX_ASSERT(!_isError, "accessing invalid state");
			return _value;
		}

		T& get() {
			WX_ASSERT(!_isError, "accessing invalid state");
			return _value;
		}

		bool isError() const {
			return _isError;
		}

		E const& getError() const {
			WX_ASSERT(_isError, "accessing invalid state");
			return _error;
		}

		E& getError() {
			WX_ASSERT(_isError, "accessing invalid state");
			return _error;
		}

	private:
		void _delete() {
			if (!_isError) {
				_value.~T();
			} else {
				_error.~E();
			}
		}

		union {
			T _value;
			T _error;
		};
		bool _isError;
	};
}

