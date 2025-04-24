#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Basic_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Basic_hpp

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<bool>
	{
		static bool Is(const Object& obj);
		static Object ToObject(bool val);
		static bool FromObject(const Object& obj);
	};
}

#endif
