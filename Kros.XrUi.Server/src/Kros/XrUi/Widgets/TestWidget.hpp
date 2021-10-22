#ifndef Kros_XrUi_Widgets_TestWidget_hpp
#define Kros_XrUi_Widgets_TestWidget_hpp

#include <memory>

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Widget.hpp"

namespace Kros::XrUi::Widgets
{
	class TestWidget :
		public Widget
	{
		public:
			TestWidget();
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;
			bool mIsHighlighted;

			virtual bool GetPointingTargetableImpl() const override;
			virtual bool GetGrabTargetableImpl() const override;
			virtual void HandlePointingStarted() override;
			virtual void HandlePointingEnded() override;
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;

			void UpdateMaterial();
	};
}

#endif
