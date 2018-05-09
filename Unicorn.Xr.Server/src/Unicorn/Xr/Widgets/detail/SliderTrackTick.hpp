#ifndef Unicorn_Xr_Widgets_detail_SliderTrackTick_hpp
#define Unicorn_Xr_Widgets_detail_SliderTrackTick_hpp

#include "Unicorn/Xr/Flow/ContentOrientation.hpp"
#include "Unicorn/Xr/Parts/Plane.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class SliderBase;

	namespace Features
	{
		class SliderBar;
	}

	namespace detail
	{
		class SliderTrackTick :
			public Widget
		{
			friend Widgets::SliderBase;
			friend Features::SliderBar;

			public:
				SliderTrackTick();
				explicit SliderTrackTick(Flow::ContentOrientation orientation);

				virtual bool GetGrabTargetable() const override;

				Flow::ContentOrientation GetFlowOrientation() const;
				void SetFlowOrientation(Flow::ContentOrientation orientation);

				double GetWidth() const;
				void SetWidth(double width);
			private:
				boost::signals2::signal<void (const std::shared_ptr<Gestures::Grab> &grab)> mGrabStarted;

				Flow::ContentOrientation mOrientation;
				double mWidth;
				std::shared_ptr<Parts::Plane> mTop;
				std::shared_ptr<Parts::Plane> mTopLeft;
				std::shared_ptr<Parts::Plane> mTopRight;
				std::shared_ptr<Parts::Plane> mBack;
				std::shared_ptr<Parts::Plane> mBottomLeft;
				std::shared_ptr<Parts::Plane> mBottomRight;
				std::shared_ptr<Parts::Plane> mBottom;

				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
				void UpdateParts();
		};
	}
}
}
}

#endif
