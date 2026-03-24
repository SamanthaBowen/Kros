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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Types_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Types_hpp

#include "Base.hpp"

namespace Kros::Core
{
	class Class;
	class ConceptClass;
	class DataClass;
}

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<Class>
	{
		static bool Is(const Object& obj);
		static Class FromObject(const Object &obj);
		static Object ToObject(const Class& obj);
	};

	template <>
	struct ObjectCaster<ConceptClass>
	{
		static bool Is(const Object& obj);
		static ConceptClass FromObject(const Object &obj);
		static Object ToObject(const ConceptClass& obj);
	};

	template <>
	struct ObjectCaster<DataClass>
	{
		static bool Is(const Object& obj);
		static DataClass FromObject(const Object &obj);
		static Object ToObject(const DataClass& obj);
	};

	template <>
	struct ObjectCaster<FiatConceptClass>
	{
		static bool Is(const Object& obj);
		static FiatConceptClass FromObject(const Object &obj);
		static Object ToObject(const FiatConceptClass& obj);
	};

	template <>
	struct ObjectCaster<FiatDataClass>
	{
		static bool Is(const Object& obj);
		static FiatDataClass FromObject(const Object &obj);
		static Object ToObject(const FiatDataClass& obj);
	};
}

#endif
