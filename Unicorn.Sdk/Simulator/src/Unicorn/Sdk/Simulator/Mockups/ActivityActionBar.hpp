#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityActionBar_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityActionBar_hpp

#include <Unicorn/Xr/Widgets/Section.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>

namespace Unicorn::Sdk::Simulator::Mockups
{
	class ActivityActionBar :
		public Xr::Widgets::Section
	{
		public:
			ActivityActionBar();
		private:
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mContainer;
	};
}

#endif
