#ifndef Unicorn_Xr_Widgets_TestWidget_hpp
#define Unicorn_Xr_Widgets_TestWidget_hpp

#include <memory>

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Widget.hpp"

namespace Unicorn::Xr::Widgets
{
	class TestWidget :
		public Widget
	{
		public:
			TestWidget();
		protected:
			virtual void HandleThemeChanged() override;
		private:
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;
			bool mIsHighlighted;

			virtual bool GetPointingTargetableImpl() const override;
			virtual bool GetGrabTargetableImpl() const override;
			virtual void HandlePointingStarted() override;
			virtual void HandlePointingEnded() override;
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;
	};
}

#endif
