#pragma once

namespace wx {
	void assertLog(char const* cond, char const* msg, char const* file, int line);
	void boundsCheckLog(int idx, int count, char const* file, int line);
	void nullCheckLog(char const* cond, char const* file, int line);
}

#define WX_ASSERT(cond, msg)                                \
	do {                                                    \
		if (!(cond)) {                                      \
			wx::assertLog(#cond, msg, __FILE__, __LINE__);  \
		}                                                   \
	} while (0)

#define WX_BOUNDS_CHECK(idx, count)                              \
	do {                                                         \
		if ((idx) < 0 || (idx) >= (count)) {                     \
			wx::boundsCheckLog(idx, count, __FILE__, __LINE__);  \
		}                                                        \
	} while (0)

#define WX_NULL_CHECK(cond)                               \
	do {                                                  \
		if (!(cond)) {                                    \
			wx::nullCheckLog(#cond, __FILE__, __LINE__);  \
		}                                                 \
	} while (0)


