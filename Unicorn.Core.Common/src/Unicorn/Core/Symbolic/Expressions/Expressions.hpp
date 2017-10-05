#ifndef Unicorn_Core_Symbolic_Expressions_Expressions_hpp

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	class Expression;

	template <typename Stream>
	Stream &operator <<(Stream &&stream, const Expression &expression);
}
}
}
}

#include "Expression.hpp"
#include "Access.hpp"
#include "Apply.hpp"
#include "ExpressionOf.hpp"
#include "Free.hpp"
#include "Invoke.hpp"
#include "Literal.hpp"
#include "Placeholder.hpp"
#include "Return.hpp"
#include "Root.hpp"
#include "SymbolOf.hpp"
#include "Throw.hpp"

#ifndef Unicorn_Core_Symbolic_Expressions_Expressions_hpp

#if \
	defined(Unicorn_Core_Symbolic_Expressions_Expression_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_Access_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_Apply_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_ExpressionOf_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_Invoke_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_Literal_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_Placeholder_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_Return_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_Root_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_SymbolOf_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_Free_hpp_1) && \
	defined(Unicorn_Core_Symbolic_Expressions_Throw_hpp_1)
#define Unicorn_Core_Symbolic_Expressions_Expressions_hpp

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	template <typename Stream>
	Stream &operator <<(Stream &&stream, const Expression &expression)
	{
		switch (expression.GetType())
		{
			case Expression::ExpressionType::Literal:
				return stream << static_cast<const Literal&>(expression);
				break;
			case Expression::ExpressionType::Root:
				return stream << static_cast<const Root&>(expression);
			case Expression::ExpressionType::Access:
				return stream << static_cast<const Access&>(expression);
			case Expression::ExpressionType::Apply:
				return stream << static_cast<const Apply&>(expression);
			case Expression::ExpressionType::ExpressionOf:
				return stream << static_cast<const ExpressionOf&>(expression);
			case Expression::ExpressionType::SymbolOf:
				return stream << static_cast<const SymbolOf&>(expression);
			case Expression::ExpressionType::Placeholder:
				return stream << static_cast<const Placeholder&>(expression);
				break;
			case Expression::ExpressionType::Invoke:
				return stream << static_cast<const Invoke&>(expression);
			case Expression::ExpressionType::Free:
				return stream << static_cast<const Free&>(expression);
			case Expression::ExpressionType::Return:
				return stream << static_cast<const Return&>(expression);
			case Expression::ExpressionType::Throw:
				return stream << static_cast<const Throw&>(expression);
		}

		throw std::logic_error("Invalid Expression Type (not a real enum value");
	}

	template <typename Stream>
	std::shared_ptr<Expression> Expression::deserialize(Stream &&stream)
	{
		ExpressionType et;
		stream >> et;

		switch (et)
		{
			case Expression::ExpressionType::Literal:
				return Literal::deserialize(stream);
				break;
			case Expression::ExpressionType::Root:
				return Root::deserialize(stream);
			case Expression::ExpressionType::Access:
				return Access::deserialize(stream);
			case Expression::ExpressionType::Apply:
				return Apply::deserialize(stream);
			case Expression::ExpressionType::ExpressionOf:
				return ExpressionOf::deserialize(stream);
			case Expression::ExpressionType::SymbolOf:
				return SymbolOf::deserialize(stream);
			case Expression::ExpressionType::Placeholder:
				return Placeholder::deserialize(stream);
				break;
			case Expression::ExpressionType::Invoke:
				return Invoke::deserialize(stream);
			case Expression::ExpressionType::Free:
				return Free::deserialize(stream);
			case Expression::ExpressionType::Return:
				return Return::deserialize(stream);
			case Expression::ExpressionType::Throw:
				return Throw::deserialize(stream);
		}

		throw std::logic_error("Invalid Expression Type (not a real enum value");
	}
}
}
}
}

#endif // #if ...

#endif // #ifndef Unicorn_Core_Symbolic_Expressions_Expressions_hpp

#endif // #ifndef Unicorn_Core_Symbolic_Expressions_Expressions_hpp
