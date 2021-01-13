#ifndef Kros_Aux_X11_Font_hpp
#define Kros_Aux_X11_Font_hpp

#include "Fontable.hpp"

namespace Kros::Aux::X11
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
