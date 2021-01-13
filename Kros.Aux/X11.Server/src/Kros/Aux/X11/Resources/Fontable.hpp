#ifndef Kros_Aux_X11_Fontable_hpp
#define Kros_Aux_X11_Fontable_hpp

#include "Resource.hpp"

namespace Kros
{
namespace Aux
{
namespace X11
{
	class Fontable :
		public Resource
	{
		protected:
			Fontable(uint32_t id);
	};
}
}
}

#endif
