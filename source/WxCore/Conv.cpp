#include "WxCore/Conv.h"
#include "WxCore/ConvFastFloat.cpp"
#include <charconv>

namespace Wx {
	Int64 StringToInt64(String const& v) {
		return StringToInt64Ex(v.Count(), v.Ptr());
	}

	Int64 StringToInt64Ex(int count, Byte const* items) {
		Int64 x = 0;
		fast_float::from_chars((char const*) items, ((char const*) items) + count, x);
		return x;
	}

	Float64 StringToFloat64(String const& v) {
		return StringToFloat64Ex(v.Count(), v.Ptr());
	}

	Float64 StringToFloat64Ex(int count, Byte const* items) {
		Float64 x = 0;
		fast_float::from_chars((char const*) items, ((char const*) items) + count, x);
		return x;
	}

	String Int64ToString(Int64 n) {
		constexpr int bufSize = 64;
		Byte buf[bufSize];
		int count = Int64ToStringEx(n, bufSize, buf);
		return String(count, buf);
	}

	int Int64ToStringEx(Int64 n, int bufCount, Byte* buf) {
		auto res = std::to_chars((char*) buf, (char*) buf + bufCount, n, 10);
		if (res.ec != std::errc()) return 0;
		return res.ptr - (char*) buf;
	}

	String Float64ToString(Float64 n) {
		constexpr int bufSize = 64;
		Byte buf[bufSize];
		int count = Float64ToStringEx(n, bufSize, buf);
		return String(count, buf);
	}

	String Float64ToStringPrec(Float64 num, int prec) {
		constexpr int bufSize = 64;
		Byte buf[bufSize];
		int count = Float64ToStringPrecEx(num, bufSize, buf, prec);
		return String(count, buf);
	}

	int Float64ToStringEx(Float64 n, int bufCount, Byte* buf)  {
		auto res = std::to_chars((char*) buf, (char*) buf + bufCount, n);
		if (res.ec != std::errc()) return 0;
		return res.ptr - (char*) buf;
	}

	int Float64ToStringPrecEx(Float64 num, int bufCount, Byte* buf, int prec) {
		auto res = std::to_chars((char*) buf, (char*) buf + bufCount, num, std::chars_format::fixed, prec);
		if (res.ec != std::errc()) return 0;
		return res.ptr - (char*) buf;
	}
}
