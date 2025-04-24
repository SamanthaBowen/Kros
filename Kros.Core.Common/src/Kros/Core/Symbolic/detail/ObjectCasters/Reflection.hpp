#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Reflection_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Reflection_hpp

#include "Base.hpp"

namespace Kros::Core
{
	class Symbol;
	class Interface;
	class Expression;
	class InterfaceDefinition;
	struct SymbolDefinition;
}

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<Symbol>
	{
		static bool Is(const Object& obj);
		static Symbol FromObject(const Object &obj);
		static Object ToObject(const Symbol& obj);
	};

	template <>
	struct ObjectCaster<Interface>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const Interface& val);
		static Interface FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<Subsymbol>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const Subsymbol& val);
		static Subsymbol FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<InterfaceDefinition>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const InterfaceDefinition& val);
		static InterfaceDefinition FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<SymbolDefinition>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const SymbolDefinition& val);
		static SymbolDefinition FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<Expression>
	{
		static bool Is(const Object& obj);
		static Expression FromObject(const Object &obj);
		static Object ToObject(const Expression& obj);
	};
}

#endif
