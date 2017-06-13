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

			virtual bool GetPointingTargetable() const override;
		private:
			std::shared_ptr<Parts::Cube> mCube;

			void HandleGestureTargeting(std::shared_ptr<Gestures::Gesture> gesture);
			virtual void HandlePointingStarted() override;
			virtual void HandlePointingEnded() override;
	};
}
}
}

#endif
