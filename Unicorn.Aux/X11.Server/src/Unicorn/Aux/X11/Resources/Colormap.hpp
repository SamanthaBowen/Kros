#ifndef Unicorn_Aux_X11_Colormap_hpp
#define Unicorn_Aux_X11_Colormap_hpp

#include "Resource.hpp"

namespace Unicorn::Aux::X11
{
	class Server;

	class Colormap :
		public Resource
	{
		friend class X11::Server;

		private:
			Colormap(uint32_t id);
	};
}

#endif
