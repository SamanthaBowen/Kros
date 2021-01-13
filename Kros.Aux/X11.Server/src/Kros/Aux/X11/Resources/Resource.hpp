#ifndef Kros_Aux_X11_Resource_hpp
#define Kros_Aux_X11_Resource_hpp

#include "Kros/Aux/X11/IdentifiedObject.hpp"

namespace Kros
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
