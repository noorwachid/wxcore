#include "wx/core/String.hpp"

namespace wx {
	void fmtBuild(String& out, wx::Int64 value);

	void fmtBuild(String& out, wx::Int32 value);

	void fmtBuild(String& out, wx::Int16 value);

	void fmtBuild(String& out, wx::Int8 value);

	void fmtBuild(String& out, wx::Float64 value);

	void fmtBuild(String& out, wx::Float32 value);

	void fmtBuild(String& out, wx::String const& value);

	void fmtBuild(String& out, wx::Span<wx::Byte> value);

    void fmtBuildRecursive(String& out, char const*& fmt);

    template <typename T, typename... Args>
    void fmtBuildRecursive(String& out, char const*& fmt, T const& value, Args const&... args) {
        while (*fmt) {
            if (fmt[0] == '{' && fmt[1] == '}') {
                fmtBuild(out, value);
                fmt += 2;

                fmtBuildRecursive(out, fmt, args...);
                return;
            }

            out.append(1, (Byte const*)fmt++);
        }
    }

    template <typename... Args>
    String fmt(char const* fmt, Args const&... args) {
		String out; 
        fmtBuildRecursive(out, fmt, args...);
		return out;
    }
}

