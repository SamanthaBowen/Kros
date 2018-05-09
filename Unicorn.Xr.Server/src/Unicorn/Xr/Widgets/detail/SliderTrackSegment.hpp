#ifndef Unicorn_Xr_Widgets_detail_SliderTrackSegment_hpp
#define Unicorn_Xr_Widgets_detail_SliderTrackSegment_hpp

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
		class SliderTrackSegment :
			public Widget
		{
			friend class Widgets::SliderBase;
			friend Features::SliderBar;

			public:
				SliderTrackSegment(Flow::ContentOrientation orientation);

				virtual bool GetGrabTargetable() const override;

				Flow::ContentOrientation GetFlowOrientation() const;
				void SetFlowOrientation(Flow::ContentOrientation orientation);

				double GetLength() const;
				void SetLength(double length);
			private:
				boost::signals2::signal<void (const std::shared_ptr<Gestures::Grab> &grab)> mGrabStarted;

				Flow::ContentOrientation mOrientation;
				double mLength;
				std::shared_ptr<Parts::Plane> mBack;
				std::shared_ptr<Parts::Plane> mEdge0;
				std::shared_ptr<Parts::Plane> mEdge1;

				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
				void UpdateParts();
		};
	}
}
}
}

#endif
