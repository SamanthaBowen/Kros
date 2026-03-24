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

#ifndef Kros_XrUi_Widgets_Features_ScalarField_hpp
#define Kros_XrUi_Widgets_Features_ScalarField_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Kros/XrUi/Sources/WrapperSource.hpp"
#include "Kros/XrUi/Widgets/Features/Label.hpp"

namespace Kros::XrUi::Widgets::Features
{
	// TODO: Allow editing value.
	// TODO: Allow measurement types like length and duration.
	class ScalarField :
		public WrapperFeature<double, Label>
	{
		public:
			ScalarField();
			ScalarField(Utils::Text::utf8 name);
			ScalarField(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<double>> source, double displayedStep = 0);
			ScalarField(std::shared_ptr<Sources::Source<double>> source, double displayedStep = 0);

			double GetDisplayedStep() const;
			void SetDisplayedStep(double displayedStep);

			virtual ~ScalarField();
		private:
			class TextSource;

			Sources::WrapperSource<double> mDisplayedStepSource;
	};
}

#endif
