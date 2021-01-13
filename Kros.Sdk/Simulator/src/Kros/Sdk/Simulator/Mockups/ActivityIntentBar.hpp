#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityIntentBar_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityIntentBar_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>
#include <Unicorn/Xr/Widgets/Features/WrapperFeature.hpp>

#include "ActivityIntent.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	//! \brief The section of the ActivityWindow where the current Intent is presented.
	class ActivityIntentBar :
		public Xr::Widgets::Features::WrapperFeature<ActivityIntent, Xr::Widgets::Containers::LinearContainer>
	{
		public:
			ActivityIntentBar();
			ActivityIntentBar(std::shared_ptr<Xr::Sources::Source<ActivityIntent>> source);

			template <typename Handler>
			boost::signals2::connection AddIntentRequestedHandler(Handler &&handler);
		private:
			boost::signals2::signal<void (const ActivityIntent &intent)> mIntentRequested;

			std::vector<Xr::Widgets::Widget*> mPathSegmentWidgetsBySegmentIndex;
			std::vector<Xr::Widgets::Features::Label*> mPathSeparatorsBySegmentIndex;

			virtual void HandleValueChanged(const std::optional<ActivityIntent> &oldValue, const std::optional<ActivityIntent> &newValue) override;

			void OnIntentRequested(const ActivityIntent &intent);
	};

	template <typename Handler>
	inline boost::signals2::connection ActivityIntentBar::AddIntentRequestedHandler(Handler &&handler)
	{
		return mIntentRequested.connect(std::forward<Handler>(handler));
	}
}

#endif
