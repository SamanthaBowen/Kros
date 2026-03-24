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

#ifndef Kros_Core_Symbolic_Expression_hpp
#define Kros_Core_Symbolic_Expression_hpp

#include <variant>
#include "Expressions/Access.hpp"
#include "Expressions/Apply.hpp"
#include "Expressions/Invoke.hpp"
#include "Expressions/Literal.hpp"
#include "Expressions/Placeholder.hpp"
#include "Expressions/ComposeLambda.hpp"
#include "Expressions/ComposeList.hpp"
#include "Expressions/ComposeStruct.hpp"

namespace Kros::Core
{
	namespace detail
	{
		using ExpressionVariant =
			std::variant
			<
				Expressions::Access, Expressions::Apply,
				Expressions::Invoke, Expressions::Literal,
				Expressions::Placeholder,
				Expressions::ComposeLambda, Expressions::ComposeList, Expressions::ComposeStruct
			>;
	}

	struct Expression :
		public detail::ExpressionVariant
	{
		public:
			template <typename S>
			friend auto& operator <<(S& lhs, const Expression& rhs)
			{
				return lhs << rhs.to_string();
			}

			Expression(Expressions::Access other);
			Expression(Expressions::Apply other);
			Expression(Expressions::Invoke other);
			Expression(Expressions::Literal other);
			Expression(Expressions::Placeholder other);

			Expression(Expressions::ComposeLambda other);
			Expression(Expressions::ComposeList other);
			Expression(Expressions::ComposeStruct other);

			bool operator ==(const Expression& rhs) const;
			bool operator !=(const Expression& rhs) const;

			std::string to_string() const;

			Expression Substituted(Expressions::Placeholder parameter, Expression argument) const&;
			Expression Substituted(Expressions::Placeholder parameter, Expression argument) &&;
	};

	inline Expression::Expression(Expressions::Access other) :
		detail::ExpressionVariant(std::move(other))
	{
	}

	inline Expression::Expression(Expressions::Apply other) :
		detail::ExpressionVariant(std::move(other))
	{
	}

	inline Expression::Expression(Expressions::Invoke other) :
		detail::ExpressionVariant(std::move(other))
	{
	}

	inline Expression::Expression(Expressions::Literal other) :
		detail::ExpressionVariant(std::move(other))
	{
	}

	inline Expression::Expression(Expressions::Placeholder other) :
		detail::ExpressionVariant(std::move(other))
	{
	}

	inline Expression::Expression(Expressions::ComposeLambda other) :
		detail::ExpressionVariant(std::move(other))
	{
	}

	inline Expression::Expression(Expressions::ComposeList other) :
		detail::ExpressionVariant(std::move(other))
	{
	}

	inline Expression::Expression(Expressions::ComposeStruct other) :
		detail::ExpressionVariant(std::move(other))
	{
	}

	inline bool Expression::operator ==(const Expression& rhs) const
	{
		return
			*this == (const detail::ExpressionVariant&)(rhs);
	}

	inline bool Expression::operator !=(const Expression& rhs) const
	{
		return !(*this == rhs);
	}

	template <typename Visitor>
	inline auto visit(Visitor&& vistor, const Expression& obj)
	{
		return
			std::visit
			(
				std::forward<Visitor>(vistor),
				(const detail::ExpressionVariant&)(obj)
			);
	}

	template <typename Visitor>
	inline auto visit(Visitor&& vistor, Expression& obj)
	{
		return
			std::visit
			(
				std::forward<Visitor>(vistor),
				(detail::ExpressionVariant&)(obj)
			);
	}

	template <typename Visitor>
	inline auto visit(Visitor&& vistor, Expression&& obj)
	{
		return
			std::visit
			(
				std::forward<Visitor>(vistor),
				std::move((detail::ExpressionVariant&)(obj))
			);
	}
};

namespace std
{
	template <>
	struct hash<Kros::Core::Expression>
	{
		inline size_t operator ()(const Kros::Core::Expression& obj) const
		{
			return hash<Kros::Core::detail::ExpressionVariant>()(obj);
		}
	};
}

#include "Expressions/SymbolicTraits.hpp"

#endif
