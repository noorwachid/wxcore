#include <cstdlib>
#include <cstdio>

namespace wx {
	void assertLog(char const* cond, char const* msg, char const* file, int line) {
		fprintf(stderr, 
			"AssertionFailure:\n"
			" condition: %s\n"  
			" message: %s\n" 
			" at: %s:%d\n",
			cond, msg, file, line); 
		abort(); 
	}

	void nullCheckLog(char const* cond, char const* file, int line) {
		fprintf(stderr, 
			"NullCheckFailure:\n"
			" condition: %s is null\n"  
			" at: %s:%d\n",
			cond, file, line); 
		abort(); 
	}

	void boundsCheckLog(int idx, int count, char const* file, int line) {
		fprintf(stderr, 
			"BoundsCheckFailure:\n"
			" condition: accessing index %d out of %d\n"  
			" at: %s:%d\n",
			idx, count, file, line); 
		abort(); 
	}
}
