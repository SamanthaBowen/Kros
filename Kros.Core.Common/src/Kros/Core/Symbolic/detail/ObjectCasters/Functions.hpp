#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Functions_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Functions_hpp

#include "Base.hpp"

namespace Kros::Core
{
	class Function;
	class Procedure;
}

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<Function>
	{
		static bool Is(const Object& obj);
		static Function FromObject(const Object &obj);
		static Object ToObject(const Function& obj);
	};

	template <>
	struct ObjectCaster<Procedure>
	{
		static bool Is(const Object& obj);
		static Procedure FromObject(const Object &obj);
		static Object ToObject(const Procedure& obj);
	};

	template <>
	struct ObjectCaster<IntrinsicFunc>
	{
		static bool Is(const Object& obj);
		static IntrinsicFunc FromObject(const Object &obj);
		static Object ToObject(const IntrinsicFunc& obj);
	};
}

#endif
