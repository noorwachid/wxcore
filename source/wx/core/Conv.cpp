#include "wx/core/Conv.hpp"
#include "wx/core/ConvFastFloat.cpp"
#include <charconv>

namespace wx {
	Int64 stringToInt64(String const& v) {
		return stringToInt64Ex(v.count(), v.ptr());
	}

	Int64 stringToInt64Ex(int count, Byte const* items) {
		Int64 x = 0;
		fast_float::from_chars((char const*) items, ((char const*) items) + count, x);
		return x;
	}

	Float64 stringToFloat64(String const& v) {
		return stringToFloat64Ex(v.count(), v.ptr());
	}

	Float64 stringToFloat64Ex(int count, Byte const* items) {
		Float64 x = 0;
		fast_float::from_chars((char const*) items, ((char const*) items) + count, x);
		return x;
	}

	String int64ToString(Int64 n) {
		constexpr int bufSize = 64;
		Byte buf[bufSize];
		int count = int64ToStringEx(n, bufSize, buf);
		return String(count, buf);
	}

	int int64ToStringEx(Int64 n, int bufCount, Byte* buf) {
		auto res = std::to_chars((char*) buf, (char*) buf + bufCount, n, 10);
		if (res.ec != std::errc()) return 0;
		return res.ptr - (char*) buf;
	}

	String float64ToString(Float64 n) {
		constexpr int bufSize = 64;
		Byte buf[bufSize];
		int count = float64ToStringEx(n, bufSize, buf);
		return String(count, buf);
	}

	String float64ToStringPrec(Float64 num, int prec) {
		constexpr int bufSize = 64;
		Byte buf[bufSize];
		int count = float64ToStringPrecEx(num, bufSize, buf, prec);
		return String(count, buf);
	}

	int float64ToStringEx(Float64 n, int bufCount, Byte* buf)  {
		auto res = std::to_chars((char*) buf, (char*) buf + bufCount, n);
		if (res.ec != std::errc()) return 0;
		return res.ptr - (char*) buf;
	}

	int float64ToStringPrecEx(Float64 num, int bufCount, Byte* buf, int prec) {
		auto res = std::to_chars((char*) buf, (char*) buf + bufCount, num, std::chars_format::fixed, prec);
		if (res.ec != std::errc()) return 0;
		return res.ptr - (char*) buf;
	}
}
