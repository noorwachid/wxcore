#pragma once

#include "wx/core/Formatter.hpp"
#include "wx/core/String.hpp"
#include <cstdio>

namespace wx {
    template <typename... Args>
    void print(char const* format, Args const&... args) {
		String out = fmt(format, args...);
		printf("%s\n", out.cptr());
    }
}
