#pragma once

namespace Wx {
	void AssertLog(char const* cond, char const* msg, char const* file, int line);
	void BoundsCheckLog(int idx, int count, char const* file, int line);
	void NullCheckLog(char const* cond, char const* file, int line);
}

#define WX_ASSERT(cond, msg)                                \
	do {                                                    \
		if (!(cond)) {                                      \
			Wx::AssertLog(#cond, msg, __FILE__, __LINE__);  \
		}                                                   \
	} while (0)

#define WX_BOUNDS_CHECK(idx, count)                              \
	do {                                                         \
		if ((idx) < 0 || (idx) >= (count)) {                     \
			Wx::BoundsCheckLog(idx, count, __FILE__, __LINE__);  \
		}                                                        \
	} while (0)

#define WX_NULL_CHECK(cond)                               \
	do {                                                  \
		if (!(cond)) {                                    \
			Wx::NullCheckLog(#cond, __FILE__, __LINE__);  \
		}                                                 \
	} while (0)


