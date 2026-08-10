#pragma once

#include "WxCore/Span.h"
#include "WxCore/Numeric.h"

namespace Wx {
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

		void Append(Byte item);

		void Append(char const* cliteral);

		void Append(String const& other);

		void Append(int count, Byte const* items);

		void Reserve(int capacity);

		int GetCapacity() const;

		int Count() const;

		bool IsEmpty() const;

		bool StartsWith(String const& prefix, bool ignoreCase = false) const;

		bool StartsWith(char const* prefix, bool ignoreCase = false) const;

		bool StartsWithEx(int count, Byte const* items, bool ignoreCase) const;

		bool EndsWith(char const* suffix, bool ignoreCase = false) const;

		bool EndsWith(String const& suffix, bool ignoreCase = false) const;

		bool EndsWithEx(int count, Byte const* items, bool ignoreCase) const;

		bool Contains(String const& query, bool ignoreCase = false) const;

		bool Contains(char const* query, bool ignoreCase = false) const;

		bool ContainsEx(int count, Byte const* items, bool ignoreCase) const;

		bool Equals(String const& query, bool ignoreCase = false) const;

		bool Equals(char const* query, bool ignoreCase = false) const;

		bool EqualsEx(int count, Byte const* items, bool ignoreCase) const;

		int Compare(String const& other) const;

		Byte* Ptr() const;

		char const* CPtr() const;

		static int CCount(char const* cliteral);

		Span<Byte> ToSpan() const {
			return Span<Byte>(Count(), Ptr());
		}

	private:

		bool IsSmall() const;

		Uint64 GetPayload() const;

		void Copy(int count, Byte const* items);

		void Move(String&& other);

		void Delete();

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

	Uint32 GetHash(char const* value);

	Uint32 GetHash(String const& value);
}
