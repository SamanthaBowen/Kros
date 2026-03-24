/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
			friend SliderBase;
			friend Features::SliderBar;

			public:
				SliderTrackTick();
				explicit SliderTrackTick(Styling::Axis axis);

				// TODO: virtual bool GetPokeTargetable() const override;

				Styling::Axis GetAxis() const;
				void SetAxis(Styling::Axis axis);

				Geometry::Length GetWidth() const;
				void SetWidth(Geometry::Length width);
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
