#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Object_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Object_hpp

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<Object>
	{
		inline static bool Is(const Object& obj)
		{
			return true;
		}

		inline static const Object& FromObject(const Object& obj) { return obj; }
		inline static Object& FromObject(Object& obj) { return obj; }
		inline static Object&& FromObject(Object&& obj) { return std::move(obj); }

		inline static const Object& ToObject(const Object& val) { return val; }
		inline static Object& ToObject(Object& val) { return val; }
		inline static Object&& ToObject(Object&& val) { return std::move(val); }
	};
}

#endif
