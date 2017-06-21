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
			inline Expressions::Apply Apply(Expressions::Expression &&keyElement, Expressions::Expression &&valueElement)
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

		DECLARE_GLOBAL_NAMESPACE(Standard, Enumtype)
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
