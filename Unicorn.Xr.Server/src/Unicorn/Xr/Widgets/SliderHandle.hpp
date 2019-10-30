#ifndef Unicorn_Xr_Widgets_SliderHandle_hpp
#define Unicorn_Xr_Widgets_SliderHandle_hpp

#include "detail/SliderControl.hpp"

namespace Unicorn::Xr::Widgets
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
