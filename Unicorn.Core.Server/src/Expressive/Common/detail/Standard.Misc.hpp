#ifndef Unicorn_Core_Expressive_Common_Standard_Misc_hpp
#define Unicorn_Core_Expressive_Common_Standard_Misc_hpp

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
		DECLARE_GLOBAL_NAMESPACE(Standard, Entry)
		{
			inline Apply Apply(Expression &&keyElement, Expression &&valueElement)
			{
				return
					Expressive::Apply
					(
						Expressive::Apply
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

		DECLARE_GLOBAL_NAMESPACE(Standard, Unit)
		{
		}

		// TODO: Remaining
	}
}
}
}
}

#endif
