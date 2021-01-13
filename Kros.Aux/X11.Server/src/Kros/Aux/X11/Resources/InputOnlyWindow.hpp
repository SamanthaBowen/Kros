#ifndef Kros_Aux_X11_InputOnlyWindow_hpp
#define Kros_Aux_X11_InputOnlyWindow_hpp

#include "Window.hpp"

namespace Kros::Aux::X11
{
	namespace detail
	{
		class ResourceManager;
	}

	class InputOnlyWindow :
		public Window
	{
			friend detail::ResourceManager;

		private:
			InputOnlyWindow
			(
				Server *server,
				uint32_t id,
				Window *parent,
				Visual *visual,
				Point point,
				Size size,
				const WindowOptions &options
			);
	};
}

#endif
