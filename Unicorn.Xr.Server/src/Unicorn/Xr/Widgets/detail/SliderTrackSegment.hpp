#ifndef Unicorn_Xr_Widgets_detail_SliderTrackSegment_hpp
#define Unicorn_Xr_Widgets_detail_SliderTrackSegment_hpp

#include "Unicorn/Xr/detail/Parts/Plane.hpp"
#include "Unicorn/Xr/Flow/ContentOrientation.hpp"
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
				SliderTrackSegment(Flow::ContentAxis axis);

				// TODO: virtual bool GetPokeTargetable() const override;

				Flow::ContentAxis GetFlowAxis() const;
				void SetFlowAxis(Flow::ContentAxis axis);

				double GetLength() const;
				void SetLength(double length);
			private:
				// TODO: boost::signals2::signal<void (const std::shared_ptr<Gestures::Poke> &grab)> mPokeStarted;

				Flow::ContentAxis mAxis;
				double mLength;
				std::shared_ptr<Xr::detail::Parts::Plane> mBack;
				std::shared_ptr<Xr::detail::Parts::Plane> mEdge0;
				std::shared_ptr<Xr::detail::Parts::Plane> mEdge1;

				virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;

				// TODO: virtual void HandlePokeStarted(const std::shared_ptr<Gestures::Poke> &poke) override;
				void UpdateParts();
		};
	}
}
}
}

#endif
