#ifndef Viejo_Property_hpp
#define Viejo_Property_hpp

#include <optional>
#include <string>
#include <mono/metadata/class.h>
#include <mono/metadata/debug-helpers.h>

namespace Mono
{
	class Method;
	class Type;
	
	class Property
	{
		public:
			using InternalType = MonoProperty;
			
			Property(const Property& other) = delete;
			Property(Property&& other);
			
			Property(InternalType* internal);
			
			~Property();
			
			InternalType* GetInternal();
			std::string GetName();
			std::optional<Method> GetGetMethod();
			std::optional<Method> GetSetMethod();
		private:
			InternalType* mInternal;
	};
}

#include "Type.hpp"

namespace Mono
{
	inline Property::Property(Property &&other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline Property::Property(InternalType* internal) :
		mInternal(internal)
	{
	}
	
	inline Property::~Property()
	{
	}
	
	inline MonoProperty* Property::GetInternal()
	{
		return mInternal;
	}
	
	inline std::string Property::GetName()
	{
		return std::string(mono_property_get_name(mInternal));
	}
	
	inline std::optional<Method> Property::GetGetMethod()
	{
		if (const auto method = mono_property_get_get_method(mInternal))
			return method;
		else
			return std::nullopt;
	}
	
	inline std::optional<Method> Property::GetSetMethod()
	{
		if (const auto method = mono_property_get_set_method(mInternal))
			return method;
		else
			return std::nullopt;
	}
}

#endif
