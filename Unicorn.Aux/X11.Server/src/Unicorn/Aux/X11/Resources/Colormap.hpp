#ifndef Unicorn_Aux_X11_Colormap_hpp
#define Unicorn_Aux_X11_Colormap_hpp

#include "Unicorn/Aux/X11/Visuals/Visual.hpp"

#include "Resource.hpp"

namespace Unicorn::Aux::X11
{
	class Screen;
	class Server;

	namespace detail
	{
		class ResourceManager;
	}

	enum class ColormapAllocationMode :
		uint8_t
	{
		None	= 0,
		All		= 1,
	};

	class Colormap :
		public Resource
	{
		friend class detail::ResourceManager;

		private:
			Screen *mScreen;
			Visual *mVisual;

			Colormap(uint32_t id, Screen *screen, Visual *visual);
			Colormap(uint32_t id, const Colormap &copyFrom);
	};
}

#include "Unicorn/Aux/X11/Screen.hpp"

#endif
