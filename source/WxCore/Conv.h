#pragma once

#include "WxCore/String.h"
#include "WxCore/Numeric.h"

namespace Wx {
	Int64 StringToInt64(String const& str);

	Float64 StringToFloat64(String const& str);

	String Int64ToString(Int64 num);

	String Float64ToString(Float64 num);

	String Float64ToStringPrec(Float64 num, int prec);

	// lower level alternative

	Int64 StringToInt64Ex(int count, Byte const* ptr);

	Float64 StringToFloat64Ex(int count, Byte const* ptr);

	/** @return the count required to represent the number */
	int Int64ToStringEx(Int64 num, int capacity, Byte* ptr);

	/** @return the count required to represent the number */
	int Float64ToStringEx(Float64 num, int capacity, Byte* ptr);

	/** @return the count required to represent the number */
	int Float64ToStringPrecEx(Float64 num, int capacity, Byte* ptr, int prec);
}
