#pragma once

#include "wx/core/String.hpp"
#include "wx/core/Numeric.hpp"

namespace wx {
	Int64 stringToInt64(String const& str);

	Float64 stringToFloat64(String const& str);

	String int64ToString(Int64 num);

	String float64ToString(Float64 num);

	String float64ToStringPrec(Float64 num, int prec);

	// lower level alternative

	Int64 stringToInt64Ex(int count, Byte const* ptr);

	Float64 stringToFloat64Ex(int count, Byte const* ptr);

	/** @return the count required to represent the number */
	int int64ToStringEx(Int64 num, int capacity, Byte* ptr);

	/** @return the count required to represent the number */
	int float64ToStringEx(Float64 num, int capacity, Byte* ptr);

	/** @return the count required to represent the number */
	int float64ToStringPrecEx(Float64 num, int capacity, Byte* ptr, int prec);
}
