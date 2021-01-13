#ifndef Kros_Sdk_Simulator_Mockups_Activities_DefaultActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_DefaultActivity_hpp

#include <Kros/XrUi/Widgets/Features/Label.hpp>

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
{
	//! \brief Fallback Activity when no Activity type is available to handle an intent.
	class DefaultActivity :
		public Activity
	{
		public:
			DefaultActivity(ActivityIntent intent);
		private:
			std::unique_ptr<XrUi::Widgets::Features::Label> mLabel;
	};
}

#endif
