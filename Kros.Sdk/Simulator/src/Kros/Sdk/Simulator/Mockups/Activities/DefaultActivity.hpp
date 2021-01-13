#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_DefaultActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_DefaultActivity_hpp

#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
{
	//! \brief Fallback Activity when no Activity type is available to handle an intent.
	class DefaultActivity :
		public Activity
	{
		public:
			DefaultActivity(ActivityIntent intent);
		private:
			std::unique_ptr<Xr::Widgets::Features::Label> mLabel;
	};
}

#endif
