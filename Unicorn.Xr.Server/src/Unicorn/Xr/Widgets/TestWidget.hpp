#ifndef Unicorn_Xr_Widgets_TestWidget_hpp
#define Unicorn_Xr_Widgets_TestWidget_hpp

#include <memory>

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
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
			virtual bool GetGrabTargetable() const override;
		private:
			std::shared_ptr<Xr::detail::Parts::Cube> mCube;

			virtual void HandlePointingStarted() override;
			virtual void HandlePointingEnded() override;
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;
	};
}
}
}

#endif
