#ifndef Unicorn_Aux_X11_InputOutputWindow_hpp
#define Unicorn_Aux_X11_InputOutputWindow_hpp

#include "Window.hpp"

namespace Unicorn::Aux::X11
{
	class Server;

	class InputOutputWindow :
		public Window
	{
		friend class X11::Server;

		public:
			// TODO: Getters for Parent, Class, Visual, Point, BorderThickness
		private:
			InputOutputWindow
			(
				uint32_t id,
				InputOutputWindow *parent,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth
			);
	};
}

#endif
