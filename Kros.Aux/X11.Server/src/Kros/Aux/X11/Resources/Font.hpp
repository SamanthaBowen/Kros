#ifndef Unicorn_Aux_X11_Font_hpp
#define Unicorn_Aux_X11_Font_hpp

#include "Fontable.hpp"

namespace Unicorn::Aux::X11
{
	namespace detail
	{
		class ResourceManager;
	}

	class Font :
		public Fontable
	{
		friend detail::ResourceManager;

		private:
			Font(uint32_t id);
	};
}

#endif
