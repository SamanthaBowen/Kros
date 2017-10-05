#ifndef Unicorn_Core_Expressive_Common_Standard_Primitives_hpp
#define Unicorn_Core_Expressive_Common_Standard_Primitives_hpp

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Common
{
	namespace Standard
	{
		DECLARE_GLOBAL_MEMBER(Standard, Bool);
		DECLARE_GLOBAL_MEMBER(Standard, Number);
		DECLARE_GLOBAL_MEMBER(Standard, Integer);
		DECLARE_GLOBAL_MEMBER(Standard, UInteger);
		DECLARE_GLOBAL_MEMBER(Standard, Floating);

		DECLARE_GLOBAL_NAMESPACE(Standard, Int)
		{
			DECLARE_SYMBOL(Bits);

			inline Expressions::Apply Apply(size_t bits)
			{
				return Expressions::Apply(expression(), Expressions::Literal(bits));
			}
		}

		DECLARE_GLOBAL_NAMESPACE(Standard, UInt)
		{
			DECLARE_SYMBOL(Bits);

			inline Expressions::Apply Apply(size_t bits)
			{
				return Expressions::Apply(expression(), Expressions::Literal(bits));
			}
		}

		DECLARE_GLOBAL_NAMESPACE(Standard, Float)
		{
			DECLARE_SYMBOL(Bits);

			inline Expressions::Apply Apply(size_t bits)
			{
				return Expressions::Apply(expression(), Expressions::Literal(bits));
			}
		}
	}
}
}
}
}

#endif
