#ifndef Unicorn_Aux_X11_Window_hpp
#define Unicorn_Aux_X11_Window_hpp

#include "Unicorn/Aux/X11/Point.hpp"

#include "Drawable.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Visual;

	enum class WindowClass
	{
		InputOutput	= 1,
		InputOnly	= 2,
	};

	class Window :
		public Drawable
	{
		public:
			// TODO: Getters for Parent, Class, Visual, Point, BorderThickness
			Visual *GetVisual();
		protected:
			Window
			(
				uint32_t id,
				WindowClass class_,
				Window *parent,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth
			);
		private:
			WindowClass mClass;
			Window *mParent;
			Visual *mVisual;
			Point mPoint;
			uint16_t mBorderThickness;
			// TODO: Other Properties
	};

	inline Visual *Window::GetVisual()
	{
		return mVisual;
	}
}
}
}

#endif
