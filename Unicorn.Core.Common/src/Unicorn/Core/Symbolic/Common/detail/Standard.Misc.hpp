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
	}
}
}
}
}

#endif
