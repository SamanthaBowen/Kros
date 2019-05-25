#ifndef Viejo_Exception_hpp
#define Viejo_Exception_hpp

#include <stdexcept>

namespace Mono
{
	class Object;
	
	class Exception :
		public std::exception
	{
		public:
			explicit Exception(Object other);
			
			operator const Object &() const;
			
			Class GetClass() const;
			UnhandledString ToString() const;
		private:
			Object mObject;
	};
}

#include "UnhandledArray.hpp"
#include "UnhandledString.hpp"

namespace Mono
{
	inline Exception::Exception(Object other) :
		mObject(std::move(other))
	{
	}
	
	inline Exception::operator const Object &() const
	{
		return mObject;
	}
	
	inline Class Exception::GetClass() const
	{
		return mObject.GetClass();
	}
	
	inline UnhandledString Exception::ToString() const
	{
		return mObject.ToString();
	}
}

#endif
