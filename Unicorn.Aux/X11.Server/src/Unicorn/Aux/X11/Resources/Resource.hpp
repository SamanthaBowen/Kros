#ifndef Unicorn_Aux_X11_Resource_hpp
#define Unicorn_Aux_X11_Resource_hpp

#include "Unicorn/Aux/X11/IdentifiedObject.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Resource :
		public IdentifiedObject
	{
		protected:
			Resource(uint32_t id);
			virtual ~Resource() = default;
	};
}
}
}

#endif
