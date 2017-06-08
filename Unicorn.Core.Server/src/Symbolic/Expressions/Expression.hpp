#ifndef Unicorn_Core_Symbolic_Expressions_Expression_hpp
#define Unicorn_Core_Symbolic_Expressions_Expression_hpp

#include <string>

#include "Utils/cloneable.hpp"
#include "Utils/equatable.hpp"
#include "Utils/Macros/EquatableMacros.hpp"

#include "../Symbol.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	class Root;
	class Access;
	class Apply;
	class ExpressionOf;
	class SymbolOf;
	class Invoke;

	class Expression :
		public Utils::equatable<Expression>, public Utils::cloneable<Expression>
	{
		public:
			enum class ExpressionType :
				char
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
			};

			template <typename Stream>
			friend Stream &operator <<(Stream &stream, Expression &expression);

			template <typename Stream>
			static std::shared_ptr<Expression> deserialize(Stream &stream);

			virtual ~Expression();

			virtual std::string ToString() const = 0;
			virtual ExpressionType GetType() const = 0;

			Access Acs(std::shared_ptr<Symbol> member) const;
			Apply Aply(Expression &&argument) const;
	};
}
}
}
}

DECLARE_AND_DEFINE_STD_HASH(Unicorn::Core::Symbolic::Expressions::Expression);

#include "Root.hpp"
#include "Access.hpp"
#include "Apply.hpp"
#include "ExpressionOf.hpp"
#include "SymbolOf.hpp"
#include "Invoke.hpp"
#include "ExpressionIo.hpp"

#endif
