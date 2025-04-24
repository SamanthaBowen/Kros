#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Structures_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Structures_hpp

#include "Base.hpp"

namespace Kros::Core
{
	class Struct;
}

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<Struct>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const Struct& val);
		static Struct FromObject(const Object& obj);
	};
}

#endif
