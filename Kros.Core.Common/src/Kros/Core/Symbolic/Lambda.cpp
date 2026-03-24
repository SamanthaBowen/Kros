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

#include "Lambda.hpp"

#include "detail/Serializer.hpp"
#include "Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	void Rename(const Placeholder& parameter, Expression& body);
	
	struct RenameVisitor
	{
		const Placeholder* Parameter;
		
		void operator ()(Access& expr) const
		{
			Rename(*Parameter, *(expr.Container));
		}
		
		void operator ()(Apply& expr) const
		{
			Rename(*Parameter, *(expr.Function));
			Rename(*Parameter, *(expr.Argument));
		}
		
		void operator ()(Invoke& expr) const
		{
			Rename(*Parameter, *(expr.Procedure));
		}
		
		void operator ()(Literal& expr) const
		{
		}
		
		void operator ()(Placeholder& expr) const
		{
			if (expr == *Parameter)
				expr = Placeholder(0);
			else
				throw invalid_argument("Lambda bodies must not use placeholders other than the parameter.");
		}

		void operator ()(ComposeLambda& expr) const
		{
			if (expr.Parameter == *Parameter)
				throw invalid_argument("Lambda compositions can not use an outside placeholder as a parameter.");

			*expr.Body = std::move(*expr.Body).Substituted(*Parameter, Placeholder(0));
		}

		void operator ()(ComposeList& expr) const
		{
			for (auto& item : expr.Items)
				Rename(*Parameter, *item);
		}

		void operator ()(ComposeStruct& expr) const
		{
			for (auto& memberOverride : expr.MemberOverrides)
				Rename(*Parameter, *memberOverride.second);
		}
	};
	
	void Rename(const Placeholder& parameter, Expression& body)
	{
		visit(RenameVisitor { &parameter }, body);
	}
	
	Expression&& Rename(Placeholder parameter, Expression&& body)
	{
		Rename(parameter, body);
		return move(body);
	}
}

void Serializer<Lambda>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	return Serializer<Expression>::Skip(data, meta, outMeta);
}

Lambda Serializer<Lambda>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return Lambda { Serializer<Expression>::Read(data, meta) };
}

void Serializer<Lambda>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Lambda& obj)
{
	Serializer<Expression>::Write(data, meta, obj.Body);
}

FiatDataClass Lambda::symbolic_type()
{
	return Standard::Lambda::value();
}

Lambda::Lambda(Expression body) :
	Lambda(Placeholder(0), move(body))
{
}

Lambda::Lambda(Placeholder parameter, Expression body) :
	Body(Rename(move(parameter), move(body)))
{
}

string Lambda::to_string() const
{
	ostringstream str;

	str << Placeholder(0).to_string() << " -> " << Body;
	return str.str();
}

namespace
{
	struct SubstituteVisitor
	{
		const Expression* Argument;

		void operator ()(Expression& expr) const
		{
			if (expr == Placeholder(0))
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
			if (expr.Parameter == Placeholder(0))
				throw invalid_argument("Lambda compositions can not use an outside placeholder as a parameter.");

			*expr.Body = std::move(*expr.Body).Substituted(Placeholder(0), *Argument);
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
			throw invalid_argument("Lambda bodies must not use placeholders other than the parameter.");
		}
	};
}

// TODO: Rename to Substitued to emphasize immutability.
Expression Lambda::Substitute(Expression argument) const&
{
	Expression body = Body;
	SubstituteVisitor { &argument }(body);

	return body;
}

Expression Lambda::Substitute(Expression argument) &&
{
	Expression body = move(Body);
	SubstituteVisitor { &argument }(body);

	return body;
}
