#ifndef Unicorn_Aux_X11_Fontable_hpp
#define Unicorn_Aux_X11_Fontable_hpp

#include "Resource.hpp"

namespace Unicorn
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
