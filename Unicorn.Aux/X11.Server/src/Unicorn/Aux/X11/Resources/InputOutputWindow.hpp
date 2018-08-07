#ifndef Unicorn_Aux_X11_InputOutputWindow_hpp
#define Unicorn_Aux_X11_InputOutputWindow_hpp

#include "Window.hpp"

namespace Unicorn::Aux::X11
{
	namespace detail
	{
		class ResourceManager;
	}

	class InputOutputWindow :
		public Window
	{
		friend detail::ResourceManager;

		private:
			// TODO: Consider spliting off a RootWindow class that inherits InputOutputWindow
			InputOutputWindow
			(
				Server *server,
				uint32_t id,
				Screen *rootScreen,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth,
				const WindowOptions &options
			);

			InputOutputWindow
			(
				Server *server,
				uint32_t id,
				InputOutputWindow *parent,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth,
				const WindowOptions &options
			);
	};
}

#endif
