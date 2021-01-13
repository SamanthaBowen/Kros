#ifndef Unicorn_Xr_Widgets_detail_SliderTrackSegment_hpp
#define Unicorn_Xr_Widgets_detail_SliderTrackSegment_hpp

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
		class SliderTrackSegment :
			public Widget
		{
			friend class Widgets::SliderBase;
			friend Features::SliderBar;

			public:
				SliderTrackSegment(Styling::Axis axis);

				// TODO: virtual bool GetPokeTargetable() const override;

				Styling::Axis GetAxis() const;
				void SetAxis(Styling::Axis axis);

				Geometry::Length GetLength() const;
				void SetLength(Geometry::Length length);
			protected:
				virtual void HandleThemeChanged() override;
			private:
				// TODO: boost::signals2::signal<void (const std::shared_ptr<Gestures::Poke> &grab)> mPokeStarted;

				Styling::Axis mAxis;
				Geometry::Length mLength;
				std::unique_ptr<Xr::detail::Parts::Plane> mBack;
				std::unique_ptr<Xr::detail::Parts::Plane> mEdge0;
				std::unique_ptr<Xr::detail::Parts::Plane> mEdge1;

				virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

				// TODO: virtual void HandlePokeStarted(const std::shared_ptr<Gestures::Poke> &poke) override;
				void UpdateParts();
		};
	}
}

#endif
