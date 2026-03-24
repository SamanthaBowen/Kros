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

#include "Expression.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

bool ObjectCaster<Expression>::Is(const Object& obj)
{
	return ObjectCaster<ExpressionVariant>::Is(obj);
}

Object ObjectCaster<Expression>::ToObject(const Expression& obj)
{
	return
		visit
		(
			[](const auto& expr)
			{
				return Object(expr);
			},
			obj
		);
}

Expression ObjectCaster<Expression>::FromObject(const Object& obj)
{
	return
		visit
		(
			[](const auto& expr)
			{
				return Expression(expr);
			},
			ObjectCaster<ExpressionVariant>::FromObject(obj)
		);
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

FiatDataClass Access::symbolic_type()			{ return Standard::Access::value(); }
FiatDataClass Apply::symbolic_type()			{ return Standard::Apply::value(); }
FiatDataClass Invoke::symbolic_type()			{ return Standard::Invoke::value(); }
FiatDataClass Literal::symbolic_type()			{ return Standard::Literal::value(); }
FiatDataClass Placeholder::symbolic_type()		{ return Standard::Placeholder::value(); }
FiatDataClass ComposeLambda::symbolic_type()	{ return Standard::ComposeLambda::value(); }
FiatDataClass ComposeList::symbolic_type()		{ return Standard::ComposeList::value(); }
FiatDataClass ComposeStruct::symbolic_type()	{ return Standard::ComposeStruct::value(); }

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
