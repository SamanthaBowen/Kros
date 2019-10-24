#ifndef Unicorn_Xr_Widgets_detail_SliderMidHandle_hpp
#define Unicorn_Xr_Widgets_detail_SliderMidHandle_hpp

#include "SliderHandle.hpp"

namespace Unicorn::Xr::Widgets::detail
{
	class SliderMidHandle :
		public SliderHandle
	{
		friend class Widgets::SliderBase;
		friend Features::ScalarSlider;

		public:
			SliderMidHandle
			(
				std::shared_ptr<Sources::Source<std::pair<double, double>>> valueSource,
				std::shared_ptr<Sources::Source<std::pair<double, double>>> boundsSource
			);

			virtual ~SliderMidHandle() = default;
		private:
			Sources::WrapperSource<std::pair<double, double>> mWrapperSource;
			Geometry::Length mLength;

			std::pair<double, double> GetValue();
			std::pair<double, double> GetValueNocrash();
			void SetValue(std::pair<double, double> value);

			Geometry::Length GetLength();
			void SetLength(Geometry::Length length);

			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

			virtual void UpdateParts() override;
	};
}

#endif
