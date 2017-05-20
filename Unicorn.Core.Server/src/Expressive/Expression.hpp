#ifndef Unicorn_Core_Expression_hpp
#define Unicorn_Core_Expression_hpp

#include <string>

#include "Utils/cloneable.hpp"
#include "Utils/equatable.hpp"
#include "Utils/Macros/EquatableMacros.hpp"

#include "Symbol.hpp"

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
	class Access;
	class Apply;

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

			virtual ~Expression();

			virtual std::string ToString() const = 0;
			virtual ExpressionType GetType() const = 0;

			Access Acs(std::shared_ptr<Symbol> member) const;
			Apply Aply(Expression &&argument) const;
	};
}
}
}

DECLARE_AND_DEFINE_STD_HASH(Unicorn::Core::Expressive::Expression);

#include "Access.hpp"
#include "Apply.hpp"

#endif
