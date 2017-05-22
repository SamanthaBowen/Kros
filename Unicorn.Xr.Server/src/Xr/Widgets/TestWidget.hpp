#ifndef Unicorn_Xr_Widgets_TestWidget_hpp
#define Unicorn_Xr_Widgets_TestWidget_hpp

#include <memory>

#include "../Parts/Cube.hpp"
#include "Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TestWidget :
		public Widget
	{
		public:
			TestWidget();
		private:
			std::shared_ptr<Parts::Cube> mCube;
			int mPointings;

			void HandleGestureMade(std::shared_ptr<Gestures::Gesture> gesture);
			void HandleGestureUnmade(std::shared_ptr<Gestures::Gesture> gesture);
			void HandlePointingMade();
			void HandlePointingUnmade();
	};
}
}
}

#endif
