#ifndef Unicorn_Xr_Widgets_detail_SliderMidHandle_hpp
#define Unicorn_Xr_Widgets_detail_SliderMidHandle_hpp

#include "SliderHandle.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace detail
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
		private:
			Sources::WrapperSource<std::pair<double, double>> mWrapperSource;
			double mLength;

			std::pair<double, double> GetValue();
			std::pair<double, double> GetValueNocrash();
			void SetValue(std::pair<double, double> value);

			double GetLength();
			void SetLength(double length);

			virtual void HandleThemeChanged() override;

			virtual void UpdateParts() override;
	};
}
}
}
}

#endif
