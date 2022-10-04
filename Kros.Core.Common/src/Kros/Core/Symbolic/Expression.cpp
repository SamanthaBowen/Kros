#include "Expression.hpp"

#include "detail/Serializers/Reflection.hpp"
#include "detail/Serializers/Object.hpp"
#include "detail/SymbolicTraits.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

Expression SymbolicTraits<Expression>::FromData(ObjectDataView data)
{
	switch (data.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::Access:
			return SymbolicTraits<Access>::FromData(data);
		case ObjectPrimitiveType::Apply:
			return SymbolicTraits<Apply>::FromData(data);
		case ObjectPrimitiveType::Invoke:
			return SymbolicTraits<Invoke>::FromData(data);
		case ObjectPrimitiveType::Literal:
			return SymbolicTraits<Literal>::FromData(data);
		case ObjectPrimitiveType::Placeholder:
			return SymbolicTraits<Placeholder>::FromData(data);
		default:
			throw bad_cast();
	}
}

ObjectData SymbolicTraits<Expression>::ToData(const Expression& obj)
{
	return
		visit
		(
			[](const auto& expr)
			{
				return SymbolicTraits<decay_t<decltype(expr)>>::ToData(expr);
			},
			obj
		);
}

Access Serializer<Access>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	auto container = Serializer<Expression>::Read(data, extra);
	auto field = Serializer<Symbol>::Read(data, extra);

	return Access { move(container), move(field) };
}

void Serializer<Access>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const Access& obj)
{
	Serializer<Expression>::Write(data, extra, *obj.Container);
	Serializer<Symbol>::Write(data, extra, obj.Field);
}

Apply Serializer<Apply>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	auto func = Serializer<Expression>::Read(data, extra);
	auto argument = Serializer<Expression>::Read(data, extra);

	return Apply { move(func), move(argument) };
}

void Serializer<Apply>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const Apply& obj)
{
	Serializer<Expression>::Write(data, extra, *obj.Function);
	Serializer<Expression>::Write(data, extra, *obj.Argument);
}

Invoke Serializer<Invoke>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	auto procedure = Serializer<Expression>::Read(data, extra);

	return Invoke { move(procedure) };
}

void Serializer<Invoke>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const Invoke& obj)
{
	Serializer<Expression>::Write(data, extra, *obj.Procedure);
}

Literal Serializer<Literal>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	return Literal { Serializer<Object>::Read(data, extra) };
}

void Serializer<Literal>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const Literal& obj)
{
	Serializer<Object>::Write(data, extra, obj.Value);
}

Placeholder Serializer<Placeholder>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	auto identifier = Serializer<Object>::Read(data, extra);

	switch (identifier.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return Placeholder { uint64_t(identifier) };
		case ObjectPrimitiveType::Interface:
		case ObjectPrimitiveType::Subsymbol:
			return Placeholder { Symbol(identifier) };
		default:
			throw bad_cast();
	}
}

void Serializer<Placeholder>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const Placeholder& obj)
{
	if (const auto identifier = get_if<uint64_t>(&obj.Identifier))
		Serializer<Object>::Write(data, extra, *identifier);
	else if (const auto identifier = get_if<Symbol>(&obj.Identifier))
		Serializer<Object>::Write(data, extra, *identifier);
	else
		throw logic_error("Internal Kros Error: Invalid Variant Value");
}

string Expression::to_string() const
{
	return
		visit
		(
			[](const auto& expr)
			{
				return expr.to_string();
			},
			*this
		);
}

string Access::to_string() const
{
	ostringstream str;

	str << *Container << "." << Field;
	return str.str();
}

string Apply::to_string() const
{
	ostringstream str;

	str << *Function << "(" << *Argument << ")";
	return str.str();
}

string Invoke::to_string() const
{
	ostringstream str;

	str << *Procedure << "!";
	return str.str();
}

string Literal::to_string() const
{
	return Value.to_literal_string();
}

string Placeholder::to_string() const
{
	ostringstream str;

	str << "_";

	std::visit
	(
		[&str](const auto& identifier)
		{
			str << identifier;
		},
		Identifier
	);

	return str.str();
}
