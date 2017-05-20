#ifndef Unicorn_Core_Expressive_Common_Standard_Primitives_hpp
#define Unicorn_Core_Expressive_Common_Standard_Primitives_hpp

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
		namespace Bool
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}
		}

		namespace Number
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}
		}

		namespace Int
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}

			// TODO: Apply
		}

		// TODO: Remaining
	}
}
}
}
}

#endif
