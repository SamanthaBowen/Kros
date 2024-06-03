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

		case ObjectPrimitiveType::ComposeLambda:
			return SymbolicTraits<ComposeLambda>::FromData(data);
		case ObjectPrimitiveType::ComposeList:
			return SymbolicTraits<ComposeList>::FromData(data);
		case ObjectPrimitiveType::ComposeStruct:
			return SymbolicTraits<ComposeStruct>::FromData(data);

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

Access Serializer<Access>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto container = Serializer<Expression>::Read(data, meta);
	auto field = Serializer<Symbol>::Read(data, meta);

	return Access { move(container), move(field) };
}

void Serializer<Access>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Access& obj)
{
	Serializer<Expression>::Write(data, meta, *obj.Container);
	Serializer<Symbol>::Write(data, meta, obj.Field);
}

Apply Serializer<Apply>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto func = Serializer<Expression>::Read(data, meta);
	auto argument = Serializer<Expression>::Read(data, meta);

	return Apply { move(func), move(argument) };
}

void Serializer<Apply>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Apply& obj)
{
	Serializer<Expression>::Write(data, meta, *obj.Function);
	Serializer<Expression>::Write(data, meta, *obj.Argument);
}

Invoke Serializer<Invoke>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto procedure = Serializer<Expression>::Read(data, meta);

	return Invoke { move(procedure) };
}

void Serializer<Invoke>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Invoke& obj)
{
	Serializer<Expression>::Write(data, meta, *obj.Procedure);
}

Literal Serializer<Literal>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return Literal { Serializer<Object>::Read(data, meta) };
}

void Serializer<Literal>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Literal& obj)
{
	Serializer<Object>::Write(data, meta, obj.Value);
}

Placeholder Serializer<Placeholder>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto identifier = Serializer<Object>::Read(data, meta);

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
			return Placeholder { object_cast<uint64_t>(identifier) };
		case ObjectPrimitiveType::Interface:
		case ObjectPrimitiveType::Subsymbol:
			return Placeholder { object_cast<Symbol>(identifier) };
		default:
			throw bad_cast();
	}
}

void Serializer<Placeholder>::Write(vector<uint8_t>& data, ObjectDataMeta* extra, const Placeholder& obj)
{
	if (const auto identifier = get_if<uint64_t>(&obj.Identifier))
		Serializer<Object>::Write(data, extra, *identifier);
	else if (const auto identifier = get_if<Symbol>(&obj.Identifier))
		Serializer<Object>::Write(data, extra, *identifier);
	else
		throw logic_error("Internal Kros Error: Invalid Variant Value");
}

ComposeLambda Serializer<ComposeLambda>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto placeholder = Serializer<Placeholder>::Read(data, meta);
	auto body = Serializer<Expression>::Read(data, meta);

	return ComposeLambda { move(placeholder), move(body) };
}

void Serializer<ComposeLambda>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const ComposeLambda& obj)
{
	Serializer<Placeholder>::Write(data, meta, obj.Parameter);
	Serializer<Expression>::Write(data, meta, *obj.Body);
}

ComposeList Serializer<ComposeList>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return ComposeList { Serializer<vector<value_ptr<Expression>>>::Read(data, meta) };
}

void Serializer<ComposeList>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const ComposeList& obj)
{
	Serializer<vector<value_ptr<Expression>>>::Write(data, meta, obj.Items);
}

ComposeStruct Serializer<ComposeStruct>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return ComposeStruct { Serializer<map<Symbol, value_ptr<Expression>>>::Read(data, meta) };
}

void Serializer<ComposeStruct>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const ComposeStruct& obj)
{
	Serializer<map<Symbol, value_ptr<Expression>>>::Write(data, meta, obj.MemberOverrides);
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

namespace
{
	struct SubstituteVisitor
	{
		const Placeholder Parameter;
		const Expression* Argument;

		void operator ()(Expression& expr) const
		{
			if (expr == Parameter)
				expr = *Argument;
			else
				return visit(*this, expr);
		}

		void operator ()(Access& expr) const
		{
			operator ()(*(expr.Container));
		}

		void operator ()(Apply& expr) const
		{
			operator ()(*(expr.Function));
			operator ()(*(expr.Argument));
		}

		void operator ()(Invoke& expr) const
		{
			operator ()(*(expr.Procedure));
		}

		void operator ()(Literal& expr) const
		{
		}

		void operator ()(ComposeLambda& expr) const
		{
			if (expr.Parameter == Parameter)
				throw invalid_argument("Lambda compositions can not use an outside placeholder as a parameter.");

			operator ()(*(expr.Body));
		}

		void operator ()(ComposeList& expr) const
		{
			for (auto& item : expr.Items)
				operator ()(*item);
		}

		void operator ()(ComposeStruct& expr) const
		{
			for (auto& memberOverride : expr.MemberOverrides)
				operator ()(*memberOverride.second);
		}

		void operator ()(Placeholder& expr) const
		{
			// Placeholders that match Parameter should already be handled by operator ()(Expression& expr).
		}
	};
}

Expression Expression::Substituted(Placeholder parameter, Expression argument) const&
{
	Expression result = *this;
	SubstituteVisitor { parameter, &argument }(result);

	return result;
}

Expression Expression::Substituted(Placeholder parameter, Expression argument) &&
{
	SubstituteVisitor { parameter, &argument }(*this);

	return *this;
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

string ComposeLambda::to_string() const
{
	ostringstream str;

	// TODO: Check if use is extraneous due to the absence of any other placeholders besides Placeholder if Placeholder = expressionof(_0).
	str << Parameter.to_string() << " -> " << *Body;
	return str.str();
}

string ComposeList::to_string() const
{
	ostringstream str;

	str << "[";

	bool isAllLiterals = true;
	bool first = true;
	for (const auto& item : Items)
	{
		if (first)
			first = false;
		else
			str << ", ";

		if (!get_if<Literal>(&*item))
			isAllLiterals = false;

		str << *item;
	}

	str << "]";

	// Use extraneous to imply inefficient expression representation when a single literal could have been used.
	if (isAllLiterals)
		return "(" + str.str() + ")";
	else
		return str.str();
}

string ComposeStruct::to_string() const
{
	ostringstream str;

	str << "{ ";

	bool isAllLiterals = true;
	bool first = true;
	for (const auto& memberOverride : MemberOverrides)
	{
		if (first)
			first = false;
		else
			str << ", ";

		if (!get_if<Literal>(&*memberOverride.second))
			isAllLiterals = false;

		str << memberOverride.first << " = " << *memberOverride.second;
	}

	str << " }";

	// Use extraneous to imply inefficient expression representation when a single literal could have been used.
	if (isAllLiterals)
		return "(" + str.str() + ")";
	else
		return str.str();
}
