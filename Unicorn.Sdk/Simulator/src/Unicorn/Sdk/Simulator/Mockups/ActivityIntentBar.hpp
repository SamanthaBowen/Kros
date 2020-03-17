#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityIntentBar_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityIntentBar_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>
#include <Unicorn/Xr/Widgets/Features/WrapperFeature.hpp>

#include "ActivityIntent.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	class ActivityIntentBar :
		public Xr::Widgets::Features::WrapperFeature<ActivityIntent, Xr::Widgets::Containers::LinearContainer>
	{
		public:
			ActivityIntentBar();
			ActivityIntentBar(std::shared_ptr<Xr::Sources::Source<ActivityIntent>> source);
		private:
			std::vector<Xr::Widgets::Widget*> mPathSegmentWidgetsBySegmentIndex;
			std::vector<Xr::Widgets::Features::Label*> mPathSeparatorsBySegmentIndex;

			virtual void HandleValueChanged(const std::optional<ActivityIntent> &oldValue, const std::optional<ActivityIntent> &newValue) override;
	};
}

#endif
