#pragma once

#define WX_FLAGS(T_)                           \
	inline T_ operator|(T_ a, T_ b) {          \
		return (T_)((int)a | (int)b);    \
	}                                          \
	inline T_ operator&(T_ a, T_ b) {          \
		return (T_)((int)a & (int)b);    \
	}                                          \
	inline T_ operator^(T_ a, T_ b) {          \
		return (T_)((int)a ^ (int)b);    \
	}										   \
	inline T_ operator~(T_ a) { 		       \
		return (T_)(~(int)a);   		       \
	}										   \
	inline void operator|=(T_& a, T_ b) {      \
		a = (T_)((int)a | (int)b);       \
	}                                          \
	inline void operator&=(T_& a, T_ b) {      \
		a = (T_)((int)a & (int)b);       \
	}                                          \
	inline void operator^=(T_& a, T_ b) {      \
		a = (T_)((int)a ^ (int)b);       \
	}

#define WX_FLAGS_CONTAIN(x_, f_) (((x_) & (f_)) == (f_))

#define WX_FLAGS_CONTAIN_PARTIAL(x_, f_) ((int)((x_) & (f_)) != 0)


