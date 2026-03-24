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

#ifndef Kros_XrUi_Widgets_SliderFilling_hpp
#define Kros_XrUi_Widgets_SliderFilling_hpp

#include "detail/SliderControl.hpp"

namespace Kros::XrUi::Widgets
{
	//! \brief Serves as the "filling" of a Slider representing the magnitude of a scalar value or the length of a range value.
	class SliderFilling :
		public detail::SliderControl
	{
		friend SliderBase;
		friend Features::ScalarSlider;

		public:
			virtual ~SliderFilling() = default;
		private:
			Sources::WrapperSource<std::pair<double, double>> mWrapperSource;
			Geometry::Length mLength;

			std::pair<double, double> GetValue();
			std::pair<double, double> GetValueNocrash();
			void SetValue(std::pair<double, double> value);

			Geometry::Length GetLength();
			void SetLength(Geometry::Length length);

			SliderFilling
			(
				std::shared_ptr<Sources::Source<std::pair<double, double>>> valueSource,
				std::shared_ptr<Sources::Source<std::pair<double, double>>> boundsSource
			);

			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void UpdateParts() override;
	};
}

#endif
