#ifndef Unicorn_Aux_X11_Pixmap_hpp
#define Unicorn_Aux_X11_Pixmap_hpp

#include "Drawable.hpp"

namespace Unicorn::Aux::X11
{
	namespace detail
	{
		class ResourceManager;
	}

	class Pixmap :
		public Drawable
	{
		private:
			Pixmap(uint32_t id, Size size, uint8_t depth);
			Pixmap(uint32_t id, const Pixmap &copyFrom);
	};
}

#endif
