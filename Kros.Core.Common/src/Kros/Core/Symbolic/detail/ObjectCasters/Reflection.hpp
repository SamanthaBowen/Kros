/*
	Kros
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
