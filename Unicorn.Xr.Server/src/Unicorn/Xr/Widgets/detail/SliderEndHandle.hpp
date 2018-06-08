#ifndef Unicorn_Xr_Widgets_detail_SliderEndHandle_hpp
#define Unicorn_Xr_Widgets_detail_SliderEndHandle_hpp

#include "SliderHandle.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace detail
{
	class SliderEndHandle :
		public SliderHandle
	{
		friend class Widgets::SliderBase;
		friend Features::ScalarSlider;

		public:
			SliderEndHandle
			(
				std::shared_ptr<Sources::Source<double>> valueSource,
				std::shared_ptr<Sources::Source<std::pair<double, double>>> boundsSource
			);
		private:
			Sources::WrapperSource<double> mWrapperSource;

			double GetValue();
			double GetValueNocrash();
			void SetValue(double value);

			virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			virtual void HandleThemeChanged() override;

			virtual void UpdateParts() override;
	};
}
}
}
}

#endif
