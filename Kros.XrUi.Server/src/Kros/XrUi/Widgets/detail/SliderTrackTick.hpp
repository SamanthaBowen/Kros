#ifndef Kros_XrUi_Widgets_detail_SliderTrackTick_hpp
#define Kros_XrUi_Widgets_detail_SliderTrackTick_hpp

#include "Kros/XrUi/detail/Parts/Plane.hpp"
#include "Kros/XrUi/Styling/Axis.hpp"
#include "Kros/XrUi/Widgets/Widget.hpp"

namespace Kros::XrUi::Widgets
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
				std::unique_ptr<XrUi::detail::Parts::Plane> mTop;
				std::unique_ptr<XrUi::detail::Parts::Plane> mTopLeft;
				std::unique_ptr<XrUi::detail::Parts::Plane> mTopRight;
				std::unique_ptr<XrUi::detail::Parts::Plane> mBack;
				std::unique_ptr<XrUi::detail::Parts::Plane> mBottomLeft;
				std::unique_ptr<XrUi::detail::Parts::Plane> mBottomRight;
				std::unique_ptr<XrUi::detail::Parts::Plane> mBottom;

				virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

				// TODO: virtual void HandlePokeStarted(const std::shared_ptr<Gestures::Poke> &poke) override;
				void UpdateParts();
		};
	}
}

#endif
