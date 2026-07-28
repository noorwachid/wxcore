#pragma once

#define FLAGS(T_)                              \
	inline T_ operator|(T_ a, T_ b) {          \
		return (T_)((Uint32)a | (Uint32)b);    \
	}                                          \
	inline T_ operator&(T_ a, T_ b) {          \
		return (T_)((Uint32)a & (Uint32)b);    \
	}                                          \
	inline T_ operator^(T_ a, T_ b) {          \
		return (Flags)((Uint32)a ^ (Uint32)b); \
	}										   \
	inline T_ operator~(T_ a) { 		       \
		return (Flags)(~(Uint32)a);   		   \
	}

#define FLAGS_CONTAIN(x_, f_) (((x_) & (f_)) == (f_))


