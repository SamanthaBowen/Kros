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

#ifndef Kros_XrUi_Widgets_SliderHandle_hpp
#define Kros_XrUi_Widgets_SliderHandle_hpp

#include "detail/SliderControl.hpp"

namespace Kros::XrUi::Widgets
{
	class SliderHandle :
		public detail::SliderControl
	{
		friend SliderBase;
		friend Features::ScalarSlider;

		private:
			Sources::WrapperSource<double> mWrapperSource;

			double GetValue();
			double GetValueNocrash();
			void SetValue(double value);

			SliderHandle
			(
				std::shared_ptr<Sources::Source<double>> valueSource,
				std::shared_ptr<Sources::Source<std::pair<double, double>>> boundsSource
			);
			
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleThemeChanged() override;

			virtual void UpdateParts() override;
	};
}

#endif
