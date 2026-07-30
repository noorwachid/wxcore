#pragma once

void AssertLog(char const* cond, char const* msg, char const* file, int line);
void BoundsCheckLog(int idx, int count, char const* file, int line);
void NullCheckLog(char const* cond, char const* file, int line);

#define ASSERT(cond, msg)                                \
	do {                                                 \
		if (!(cond)) {                                   \
			AssertLog(#cond, msg, __FILE__, __LINE__);   \
		}                                                \
	} while (0)

#define BOUNDS_CHECK(idx, count)                              \
	do {                                                      \
		if ((idx) < 0 || (idx) >= (count)) {                  \
			BoundsCheckLog(idx, count, __FILE__, __LINE__);   \
		}                                                     \
	} while (0)

#define NULL_CHECK(cond)                               \
	do {                                               \
		if (!(cond)) {                                 \
			NullCheckLog(#cond, __FILE__, __LINE__);   \
		}                                              \
	} while (0)


