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

				// TODO: virtual bool GetPokeTargetable() const override;

				Flow::ContentOrientation GetFlowOrientation() const;
				void SetFlowOrientation(Flow::ContentOrientation orientation);

				double GetLength() const;
				void SetLength(double length);
			private:
				// TODO: boost::signals2::signal<void (const std::shared_ptr<Gestures::Poke> &grab)> mPokeStarted;

				Flow::ContentOrientation mOrientation;
				double mLength;
				std::shared_ptr<Parts::Plane> mBack;
				std::shared_ptr<Parts::Plane> mEdge0;
				std::shared_ptr<Parts::Plane> mEdge1;

				// TODO: virtual void HandlePokeStarted(const std::shared_ptr<Gestures::Poke> &poke) override;
				void UpdateParts();
		};
	}
}
}
}

#endif
