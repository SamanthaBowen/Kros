#ifndef Unicorn_Xr_Widgets_detail_SliderTrackTick_hpp
#define Unicorn_Xr_Widgets_detail_SliderTrackTick_hpp

#include "Unicorn/Xr/detail/Parts/Plane.hpp"
#include "Unicorn/Xr/Styling/Axis.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn::Xr::Widgets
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
				explicit SliderTrackTick(Styling::Axis axis);

				// TODO: virtual bool GetPokeTargetable() const override;

				Styling::Axis GetAxis() const;
				void SetAxis(Styling::Axis axis);

				Geometry::Length GetWidth() const;
				void SetWidth(Geometry::Length width);
			protected:
				virtual void HandleThemeChanged() override;
			private:
				// TODO: boost::signals2::signal<void (const std::shared_ptr<Gestures::Poke> &poke)> mPokeStarted;

				Styling::Axis mAxis;
				Geometry::Length mWidth;
				std::unique_ptr<Xr::detail::Parts::Plane> mTop;
				std::unique_ptr<Xr::detail::Parts::Plane> mTopLeft;
				std::unique_ptr<Xr::detail::Parts::Plane> mTopRight;
				std::unique_ptr<Xr::detail::Parts::Plane> mBack;
				std::unique_ptr<Xr::detail::Parts::Plane> mBottomLeft;
				std::unique_ptr<Xr::detail::Parts::Plane> mBottomRight;
				std::unique_ptr<Xr::detail::Parts::Plane> mBottom;

				virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

				// TODO: virtual void HandlePokeStarted(const std::shared_ptr<Gestures::Poke> &poke) override;
				void UpdateParts();
		};
	}
}

#endif
