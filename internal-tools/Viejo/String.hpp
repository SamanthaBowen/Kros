#ifndef Viejo_String_hpp
#define Viejo_String_hpp

#include <string>
#include <string_view>

namespace Mono
{
	class Object;
	class UnhandledString;
	
	class String
	{
		public:
			String(UnhandledString other);
			
			operator std::string() const;
			operator std::u16string_view() const;
			operator std::u16string() const;
			operator UnhandledString() const;
			operator Object() const;
			
			bool operator ==(std::u16string_view rhs) const;
			bool operator ==(const UnhandledString &rhs) const;
			
			char16_t operator [](size_t pos) const;
			char16_t at(size_t pos) const;
			
			size_t size() const;
			size_t length() const;
			bool empty() const;
		private:
			Object mObject;
			
			MonoString* GetInternal() const;
	};
}

#include "Object.hpp"
#include "UnhandledString.hpp"

namespace Mono
{
	inline String::String(UnhandledString other) :
		mObject((MonoObject*)(other.GetInternal()))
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
}

#endif
