#pragma once

#include "wx/core/Span.hpp"
#include "wx/core/Numeric.hpp"

#define WX_SSPAN(x_) wx::Span<wx::Byte>(wx::String::ccount(x_), (wx::Byte const*) x_)

namespace wx {
	class String {
	public:
		String();

		String(char const* cliteral);

		String(int count, Byte const* items);

		String(String const& other);

		String(String&& other);

		~String();

		void operator=(char const* cliteral);

		void operator=(String const& other);

		void operator=(String&& other);

		friend bool operator==(String const& a, String const& b);

		friend bool operator!=(String const& a, String const& b);

		Byte operator[](int index) const;

		Byte& operator[](int index);

		void append(char const* cliteral);

		void append(String const& other);

		void append(int count, Byte const* items);

		void insert(int index, char const* cliteral);

		void insert(int index, String const& other);

		void insert(int index, int count, Byte const* items);

		void remove(int index, int count = -1);

		void reserve(int capacity);

		void clear();

		int getCapacity() const;

		int count() const;

		bool isEmpty() const;

		bool startsWith(String const& prefix, bool ignoreCase = false) const;

		bool startsWith(char const* prefix, bool ignoreCase = false) const;

		bool startsWithEx(int count, Byte const* items, bool ignoreCase) const;

		bool endsWith(char const* suffix, bool ignoreCase = false) const;

		bool endsWith(String const& suffix, bool ignoreCase = false) const;

		bool endsWithEx(int count, Byte const* items, bool ignoreCase) const;

		bool contains(String const& query, bool ignoreCase = false) const;

		bool contains(char const* query, bool ignoreCase = false) const;

		bool containsEx(int count, Byte const* items, bool ignoreCase) const;

		bool equals(String const& query, bool ignoreCase = false) const;

		bool equals(char const* query, bool ignoreCase = false) const;

		bool equalsEx(int count, Byte const* items, bool ignoreCase) const;

		int compare(String const& other) const;

		Byte* ptr() const;

		char const* cptr() const;

		static int ccount(char const* cliteral);

		Span<Byte> toSpan() const {
			return Span<Byte>(count(), ptr());
		}

	private:

		bool _isSmall() const;

		Uint64 _getPayload() const;

		void _copy(int count, Byte const* items);

		void _move(String&& other);

		void _delete();

	private:
		static constexpr int _embeddedCapacity = 15;
		Uint64 _tag; // 1 bit tag, 48 bit pointer or 32 bit count
		union {
			struct {
				int capacity;
				int count;
			} _heap;
			Byte _embedded[_embeddedCapacity + 1];
		};
	};

	Uint32 getHash(char const* value);

	Uint32 getHash(String const& value);

	Uint32 getHash(int count, Byte const* ptr);
}
