#ifndef Unicorn_Xr_Widgets_SliderFilling_hpp
#define Unicorn_Xr_Widgets_SliderFilling_hpp

#include "detail/SliderControl.hpp"

namespace Unicorn::Xr::Widgets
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
