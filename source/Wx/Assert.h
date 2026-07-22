#pragma once

void assertLog(char const* cond, char const* msg, char const* file, int line);
void boundsCheckLog(int idx, int count, char const* file, int line);
void nullCheckLog(char const* cond, char const* file, int line);

#define ASSERT(cond, msg)                                \
	do {                                                 \
		if (!(cond)) {                                   \
			assertLog(#cond, msg, __FILE__, __LINE__);   \
		}                                                \
	} while (0)

#define BOUNDS_CHECK(idx, count)                              \
	do {                                                      \
		if ((idx) < 0 || (idx) >= (count)) {                  \
			boundsCheckLog(idx, count, __FILE__, __LINE__);   \
		}                                                     \
	} while (0)

#define NULL_CHECK(cond)                               \
	do {                                               \
		if (!(cond)) {                                 \
			nullCheckLog(#cond, __FILE__, __LINE__);   \
		}                                              \
	} while (0)


