#ifndef Unicorn_Core_Expressive_Common_Standard_Math_hpp
#define Unicorn_Core_Expressive_Common_Standard_Math_hpp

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
		namespace Math
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}

			namespace Not
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&uni)
				{
					return Expressive::Apply(expression(), uni);
				}
			}

			namespace Or
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&left, Expression &&right)
				{
					return Expressive::Apply(Expressive::Apply(expression(), left), right);
				}
			}

			namespace And
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&left, Expression &&right)
				{
					return Expressive::Apply(Expressive::Apply(expression(), left), right);
				}
			}

			namespace Plus
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&left, Expression &&right)
				{
					return Expressive::Apply(Expressive::Apply(expression(), left), right);
				}
			}

			namespace Negate
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&uni)
				{
					return Expressive::Apply(expression(), uni);
				}
			}

			namespace Minus
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&left, Expression &&right)
				{
					return Expressive::Apply(Expressive::Apply(expression(), left), right);
				}
			}

			namespace Multiply
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&left, Expression &&right)
				{
					return Expressive::Apply(Expressive::Apply(expression(), left), right);
				}
			}

			namespace Divide
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&left, Expression &&right)
				{
					return Expressive::Apply(Expressive::Apply(expression(), left), right);
				}
			}

			namespace Modulo
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&left, Expression &&right)
				{
					return Expressive::Apply(Expressive::Apply(expression(), left), right);
				}
			}

			namespace Abs
			{
				extern const std::shared_ptr<Symbol> symbol;
				inline Access expression()
				{
					return Math::expression().Acs(symbol);
				}

				inline Apply Apply(Expression &&uni)
				{
					return Expressive::Apply(expression(), uni);
				}
			}
		}
	}
}
}
}
}

#endif
