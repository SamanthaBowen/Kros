#ifndef Unicorn_Aux_X11_InputOnlyWindow_hpp
#define Unicorn_Aux_X11_InputOnlyWindow_hpp

#include "Window.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class InputOnlyWindow :
		public Window
	{
		public:
			// TODO: Getters for Parent, Class, Visual, Point, BorderThickness
		private:
			InputOnlyWindow
			(
				uint32_t id,
				Window *parent,
				Visual *visual,
				const Point &point,
				const Size &size,
			);
	};
}
}
}

#endif
