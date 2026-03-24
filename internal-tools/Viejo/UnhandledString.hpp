/*
	Viejo
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Viejo_UnhandledString_hpp
#define Viejo_UnhandledString_hpp

#include <string>
#include <boost/locale/encoding_utf.hpp>

namespace Mono
{
	class Domain;
	class UnhandledObject;
	class String;
	
	class UnhandledString
	{
		friend Domain;
		friend UnhandledObject;
		friend String;
		
		public:
			~UnhandledString();
			
			MonoString* GetInternal() const;
			
			operator UnhandledObject() const;
			operator std::string() const;
			operator std::u16string() const;
			
			bool operator ==(std::u16string_view rhs) const;
			bool operator ==(const UnhandledString &rhs) const;
			
			char16_t operator [](size_t pos) const;
			char16_t at(size_t pos) const;
			
			size_t size() const;
			size_t length() const;
			bool empty() const;
			
			UnhandledString ToString() const;
		private:
			MonoString* mInternal;
			
			UnhandledString(const UnhandledString& other) = delete;
			UnhandledString(UnhandledString&& other);
			
			UnhandledString(MonoString* internal);
			
			operator std::u16string_view() const;
	};
}

namespace Mono
{
	inline UnhandledString::UnhandledString(UnhandledString&& other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline UnhandledString::UnhandledString(MonoString* internal) :
		mInternal(std::exchange(internal, nullptr)) // Erase the argument so the conservative scanner can collect.
	{
	}
	
	inline UnhandledString::~UnhandledString()
	{
		// Erase the internal pointer so the conservative scanner can collect.
		mInternal = nullptr;
	}
	
	inline MonoString* UnhandledString::GetInternal() const
	{
		return mInternal;
	}
	
	inline UnhandledString::operator UnhandledObject() const
	{
		return (MonoObject*)(mInternal);
	}
	
	inline bool UnhandledString::operator ==(std::u16string_view rhs) const
	{
		return (std::u16string_view(*this) == rhs);
	}
	
	inline bool UnhandledString::operator ==(const UnhandledString &rhs) const
	{
		return (std::u16string_view(*this) == std::u16string_view(rhs));
	}
	
	inline UnhandledString::operator std::string() const
	{
		const auto stringUtf16 = std::u16string_view(*this);
		
		return boost::locale::conv::utf_to_utf<char>(stringUtf16.begin(), stringUtf16.end());
	}
	
	inline UnhandledString::operator std::u16string_view() const
	{
		return
			std::u16string_view
			(
				(char16_t*)(mono_string_chars(mInternal)),
				mono_string_length(mInternal)
			);
	}
	
	inline UnhandledString::operator std::u16string() const
	{
		return
			std::u16string
			(
				(char16_t*)(mono_string_chars(mInternal)),
				mono_string_length(mInternal)
			);
	}
	
	inline char16_t UnhandledString::operator [](size_t pos) const
	{
		return ((char16_t*)(mono_string_chars(mInternal)))[pos];
	}
	
	inline char16_t UnhandledString::at(size_t pos) const
	{
		return std::u16string_view(*this).at(pos);
	}
	
	inline size_t UnhandledString::size() const
	{
		return mono_string_length(mInternal);
	}
	
	inline size_t UnhandledString::length() const
	{
		return size();
	}
	
	inline bool UnhandledString::empty() const
	{
		return size() == 0;
	}
	
	inline UnhandledString UnhandledString::ToString() const
	{
		return UnhandledObject(*this).ToString();
	}
}

#endif
