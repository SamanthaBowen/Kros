#ifndef Unicorn_Core_Expressive_Common_Standard_Misc_hpp
#define Unicorn_Core_Expressive_Common_Standard_Misc_hpp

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
		DECLARE_GLOBAL_NAMESPACE(Standard, Entry)
		{
			DECLARE_SYMBOL(KeyElement);
			DECLARE_SYMBOL(ValueElement);

			template <typename E0, typename E1>
			inline Expressions::Apply Apply(E0 &&keyElement, E1 &&valueElement)
			{
				return
					Expressions::Apply
					(
						Expressions::Apply
						(
							expression(),
							keyElement
						),
						valueElement
					);
			}

			DECLARE_FIELD(Key);
			DECLARE_FIELD(Value);
		}

		DECLARE_GLOBAL_MEMBER(Standard, Unit);
		DECLARE_GLOBAL_MEMBER(Standard, Tuple);

		DECLARE_GLOBAL_NAMESPACE(Standard, Enumclass)
		{
			DECLARE_FIELD(Values);
		}

		DECLARE_GLOBAL_MEMBER(Standard, Exception);
		DECLARE_GLOBAL_UNARY_OPERATOR(Standard, Throws);

		DECLARE_GLOBAL_NAMESPACE(Standard, Event)
		{
			inline Expressions::Apply Apply(Expressions::Expression &&inputType)
			{
				return
						Expressions::Apply
					(
						expression(),
						inputType
					);
			}

			DECLARE_FIELD(Subscribe);
			//DECLARE_FIELD(Unsubscribe);
		}

		DECLARE_GLOBAL_MEMBER(Standard, Subscription);

		DECLARE_GLOBAL_MEMBER(Standard, Null);

		DECLARE_GLOBAL_NAMESPACE(Standard, Struct)
		{
			DECLARE_SYMBOL(Members);

			inline Expressions::Apply Apply(Expressions::Expression &&members)
			{
				return
					Expressions::Apply
					(
						expression(),
						members
					);
			}
		}
	}
}
}
}
}

#endif
