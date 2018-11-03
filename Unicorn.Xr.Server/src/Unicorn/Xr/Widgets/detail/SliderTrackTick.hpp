#ifndef Unicorn_Xr_Widgets_detail_SliderTrackTick_hpp
#define Unicorn_Xr_Widgets_detail_SliderTrackTick_hpp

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
		class SliderTrackTick :
			public Widget
		{
			friend Widgets::SliderBase;
			friend Features::SliderBar;

			public:
				SliderTrackTick();
				explicit SliderTrackTick(Flow::ContentAxis axis);

				// TODO: virtual bool GetPokeTargetable() const override;

				Flow::ContentAxis GetFlowAxis() const;
				void SetFlowAxis(Flow::ContentAxis axis);

				Geometry::Length GetWidth() const;
				void SetWidth(Geometry::Length width);
			private:
				// TODO: boost::signals2::signal<void (const std::shared_ptr<Gestures::Poke> &poke)> mPokeStarted;

				Flow::ContentAxis mAxis;
				Geometry::Length mWidth;
				std::unique_ptr<Xr::detail::Parts::Plane> mTop;
				std::unique_ptr<Xr::detail::Parts::Plane> mTopLeft;
				std::unique_ptr<Xr::detail::Parts::Plane> mTopRight;
				std::unique_ptr<Xr::detail::Parts::Plane> mBack;
				std::unique_ptr<Xr::detail::Parts::Plane> mBottomLeft;
				std::unique_ptr<Xr::detail::Parts::Plane> mBottomRight;
				std::unique_ptr<Xr::detail::Parts::Plane> mBottom;

				virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;

				// TODO: virtual void HandlePokeStarted(const std::shared_ptr<Gestures::Poke> &poke) override;
				void UpdateParts();
		};
	}
}
}
}

#endif
