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
		static Interface Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Interface& obj);
	};

	template <>
	struct Serializer<Subsymbol>
	{
		static Subsymbol Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Subsymbol& obj);
	};

	template <>
	struct Serializer<InterfaceDefinition>
	{
		static InterfaceDefinition Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const InterfaceDefinition& obj);
	};

	template <>
	struct Serializer<SymbolDefinition>
	{
		static SymbolDefinition Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const SymbolDefinition& obj);
	};

	template <>
	struct Serializer<Expression> :
		SerializerObject<Expression>
	{
	};

	template <>
	struct Serializer<Expressions::Access>
	{
		static Expressions::Access Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Expressions::Access& obj);
	};

	template <>
	struct Serializer<Expressions::Apply>
	{
		static Expressions::Apply Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Expressions::Apply& obj);
	};

	template <>
	struct Serializer<Expressions::Invoke>
	{
		static Expressions::Invoke Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Expressions::Invoke& obj);
	};

	template <>
	struct Serializer<Expressions::Literal>
	{
		static Expressions::Literal Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Expressions::Literal& obj);
	};

	template <>
	struct Serializer<Expressions::Placeholder>
	{
		static Expressions::Placeholder Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Expressions::Placeholder& obj);
	};
}

#endif
