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
