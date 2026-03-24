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

#ifndef Kros_Core_Symbolic_detail_Serializers_Reflection_hpp
#define Kros_Core_Symbolic_detail_Serializers_Reflection_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"
#include "Object.hpp"

namespace Kros::Core
{
	class Interface;
	class Subsymbol;
	class InterfaceDefinition;
	class SymbolDefinition;

	namespace Expressions
	{
		struct Access;
		struct Apply;
		struct Invoke;
		struct Literal;
		struct Placeholder;
		struct ComposeLambda;
		struct ComposeList;
		struct ComposeStruct;
	}
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<Symbol> :
		SerializerObject<Symbol>
	{
	};

	template <>
	struct Serializer<Interface>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Interface Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Interface& obj);
	};

	template <>
	struct Serializer<Subsymbol>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Subsymbol Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Subsymbol& obj);
	};

	template <>
	struct Serializer<InterfaceDefinition>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static InterfaceDefinition Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const InterfaceDefinition& obj);
	};

	template <>
	struct Serializer<SymbolDefinition>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static SymbolDefinition Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const SymbolDefinition& obj);
	};

	template <>
	struct Serializer<Expression> :
		SerializerObject<Expression>
	{
	};

	template <>
	struct Serializer<Expressions::Access>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Expressions::Access Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Expressions::Access& obj);
	};

	template <>
	struct Serializer<Expressions::Apply>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Expressions::Apply Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Expressions::Apply& obj);
	};

	template <>
	struct Serializer<Expressions::Invoke>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Expressions::Invoke Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Expressions::Invoke& obj);
	};

	template <>
	struct Serializer<Expressions::Literal>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Expressions::Literal Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Expressions::Literal& obj);
	};

	template <>
	struct Serializer<Expressions::Placeholder>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Expressions::Placeholder Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Expressions::Placeholder& obj);
	};

	template <>
	struct Serializer<Expressions::ComposeLambda>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Expressions::ComposeLambda Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Expressions::ComposeLambda& obj);
	};

	template <>
	struct Serializer<Expressions::ComposeList>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Expressions::ComposeList Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Expressions::ComposeList& obj);
	};

	template <>
	struct Serializer<Expressions::ComposeStruct>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Expressions::ComposeStruct Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Expressions::ComposeStruct& obj);
	};
}

#endif
