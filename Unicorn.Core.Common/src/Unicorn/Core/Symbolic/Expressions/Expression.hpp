#ifndef Unicorn_Core_Symbolic_Expressions_Expression_hpp
#define Unicorn_Core_Symbolic_Expressions_Expression_hpp

#include <string>
#include <unordered_map>

#include <Unicorn/Utils/cloneable.hpp>
#include <Unicorn/Utils/comparable.hpp>
#include <Unicorn/Utils/equatable.hpp>
#include <Unicorn/Utils/poly_any.hpp>
#include <Unicorn/Utils/Macros/HashableMacros.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Core/Symbolic/Symbol.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	class Expression :
		public Utils::comparable<Expression>, public Utils::cloneable<Expression>
	{
		public:
			enum class ExpressionType :
				unsigned char
			{
				// Regular
				Literal			= 0x10,
				Root			= 0x11,
				Access			= 0x12,
				Apply			= 0x13,

				// Reflection
				ExpressionOf	= 0x20,
				SymbolOf		= 0x21,

				// Placeholders
				Placeholder		= 0x30,

				// Procedural
				Invoke			= 0x40,

				// Management
				Free			= 0x50,

				// Result
				Return			= 0x60,
				Throw			= 0x61,
			};

			template <typename Stream>
			static std::shared_ptr<Expression> deserialize(Stream &&stream);

			virtual ~Expression() = default;

			virtual Utils::Text::utf8 ToString() const = 0;
			virtual ExpressionType GetType() const = 0;

			virtual Utils::poly_any<Expression> Substituted
			(
				const Expression &oldExpression,
				const Expression &newExpression
			) const = 0;

			virtual bool PatternMatches
			(
				const Expression &expression,
				std::unordered_map<Symbol, std::shared_ptr<const Expression>> &placeholderValues
			) const { return false; }
	};
}
}
}
}

DECLARE_AND_DEFINE_STD_HASH(Unicorn::Core::Symbolic::Expressions::Expression);

// TODO: Uncomment this out and fix the compile cycle nonsense.
#define Unicorn_Core_Symbolic_Expressions_Expression_hpp_1
//#include "Expressions.hpp"

#endif
