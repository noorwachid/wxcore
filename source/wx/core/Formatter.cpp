#include "wx/core/Formatter.hpp"
#include "wx/core/Conv.hpp"

namespace wx {
	void fmtBuild(String& out, wx::Int64 value) {
		wx::String str = wx::int64ToString(value);
		out.append(str);
	}

	void fmtBuild(String& out, wx::Int32 value) {
		wx::String str = wx::int64ToString(value);
		out.append(str);
	}

	void fmtBuild(String& out, wx::Int16 value) {
		wx::String str = wx::int64ToString(value);
		out.append(str);
	}

	void fmtBuild(String& out, wx::Int8 value) {
		wx::String str = wx::int64ToString(value);
		out.append(str);
	}

	void fmtBuild(String& out, wx::Float64 value) {
		wx::String str = wx::int64ToString(value);
		out.append(str);
	}

	void fmtBuild(String& out, wx::Float32 value) {
		wx::String str = wx::int64ToString(value);
		out.append(str);
	}

	void fmtBuild(String& out, wx::String const& value) {
		out.append(value);
	}

	void fmtBuild(String& out, wx::Span<wx::Byte> value) {
		out.append(value.count(), value.ptr());
	}

    void fmtBuildRecursive(String& out, char const*& fmt) {
        while (*fmt)
            out.append(1, (Byte const*)fmt++);
    }
}
