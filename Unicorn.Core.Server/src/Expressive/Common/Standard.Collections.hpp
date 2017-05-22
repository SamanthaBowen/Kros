#ifndef Unicorn_Core_Expressive_Common_Standard_Collections_hpp
#define Unicorn_Core_Expressive_Common_Standard_Collections_hpp

#include <memory>

#include "Standard.hpp"

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
namespace Common
{
	namespace Standard
	{
		namespace Collections
		{
			extern const std::shared_ptr<Symbol> symbol;
			Access expression()
			{
				return Standard::expression().Acs(symbol);
			}

			// TODO: Operations such as Count, Contains, etc.

			namespace Collection
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Collections::expression().Acs(symbol);
				}

				Apply Apply(Expression &&elementType)
				{
					return Expressive::Apply(expression(), elementType);
				}

				namespace Count
				{
					extern const std::shared_ptr<Symbol> symbol;
				}
			}

			namespace List
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Collections::expression().Acs(symbol);
				}

				Apply Apply(Expression &&elementType)
				{
					return Expressive::Apply(expression(), elementType);
				}

				// TODO: Instance? Empty? AppendLeft/Right? Item Access []? misc?
			}

			namespace Set
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Collections::expression().Acs(symbol);
				}

				Apply Apply(Expression &&elementType)
				{
					return Expressive::Apply(expression(), elementType);
				}

				// TODO: misc?
			}

			// TODO: Remaining
		}
	}
}
}
}
}

#endif
