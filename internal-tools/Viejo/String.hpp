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

#ifndef Viejo_String_hpp
#define Viejo_String_hpp

#include <string>
#include <string_view>

namespace Mono
{
	class UnhandledObject;
	class Object;
	class UnhandledString;
	
	class String
	{
		public:
			String(const UnhandledString& other);
			String(UnhandledString&& other);
			explicit String(UnhandledObject other);
			
			operator std::string() const;
			operator std::u16string_view() const;
			operator std::u16string() const;
			
			operator UnhandledString() const;
			operator UnhandledObject() const;
			operator Object() const;
			
			bool operator ==(std::u16string_view rhs) const;
			bool operator ==(const UnhandledString &rhs) const;
			
			char16_t operator [](size_t pos) const;
			char16_t at(size_t pos) const;
			
			size_t size() const;
			size_t length() const;
			bool empty() const;
			
			UnhandledString ToString() const;
		private:
			Object mObject;
			
			MonoString* GetInternal() const;
	};
}

#include "Object.hpp"
#include "UnhandledString.hpp"

namespace Mono
{
	inline String::String(const UnhandledString& other) :
		mObject((MonoObject*)(other.GetInternal()))
	{
	}
	
	inline String::String(UnhandledString&& other) :
		mObject((MonoObject*)(std::exchange(other.mInternal, nullptr)))
	{
	}
	
	inline String::String(UnhandledObject other) :
		String(UnhandledString(std::move(other)))
	{
	}
	
	inline MonoString* String::GetInternal() const
	{
		return (MonoString*)(mObject.GetInternal());
	}
	
	inline String::operator std::string() const
	{
		return std::string(UnhandledString(GetInternal()));
	}
	
	inline String::operator std::u16string_view() const
	{
		return std::u16string_view(UnhandledString(GetInternal()));
	}
	
	inline String::operator std::u16string() const
	{
		return std::u16string(UnhandledString(GetInternal()));
	}
	
	inline String::operator UnhandledString() const
	{
		return UnhandledString(GetInternal());
	}
	
	inline String::operator UnhandledObject() const
	{
		return mObject;
	}
	
	inline String::operator Object() const
	{
		return mObject;
	}
	
	inline bool String::operator ==(std::u16string_view rhs) const
	{
		return UnhandledString(GetInternal()) == rhs;
	}
	
	inline bool String::operator ==(const UnhandledString &rhs) const
	{
		return UnhandledString(GetInternal()) == rhs;
	}
	
	inline char16_t String::operator [](size_t pos) const
	{
		return UnhandledString(GetInternal())[pos];
	}
	
	inline char16_t String::at(size_t pos) const
	{
		return UnhandledString(GetInternal()).at(pos);
	}
	
	inline size_t String::size() const
	{
		return UnhandledString(GetInternal()).size();
	}
	
	inline size_t String::length() const
	{
		return UnhandledString(GetInternal()).length();
	}
	
	inline bool String::empty() const
	{
		return UnhandledString(GetInternal()).empty();
	}
	
	inline UnhandledString String::ToString() const
	{
		return UnhandledObject(*this).ToString();
	}
}

#endif
