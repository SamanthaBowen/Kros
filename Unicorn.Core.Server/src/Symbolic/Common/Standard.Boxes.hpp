#ifndef Unicorn_Core_Expressive_Common_Standard_Boxes_hpp
#define Unicorn_Core_Expressive_Common_Standard_Boxes_hpp

#include <memory>

#include "../../Symbolic/Common/detail/DeclarationMacros.hpp"
#include "../../Symbolic/Common/Standard.hpp"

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
		DECLARE_STANDARD_GLOBAL_NAMESPACE(Boxes)
		{
			DECLARE_GLOBAL_NAMESPACE(Boxes, Mutating)
			{
				DECLARE_FIELD(Get);
			}

			DECLARE_GLOBAL_NAMESPACE(Boxes, Out)
			{
				DECLARE_FIELD(Set);
			}

			DECLARE_GLOBAL_MEMBER(Boxes, Mutable);

			DECLARE_GLOBAL_MEMBER(Boxes, Intersection);
			DECLARE_GLOBAL_MEMBER(Boxes, Union);

			DECLARE_GLOBAL_MEMBER(Boxes, Nullable);
			DECLARE_GLOBAL_MEMBER(Boxes, Optional);
		}
	}
}
}
}
}

#endif
