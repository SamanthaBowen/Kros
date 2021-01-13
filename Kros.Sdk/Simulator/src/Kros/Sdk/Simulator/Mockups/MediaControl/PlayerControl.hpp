#ifndef Unicorn_Sdk_Simulator_Mockups_MediaControl_PlayerControl_hpp
#define Unicorn_Sdk_Simulator_Mockups_MediaControl_PlayerControl_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/WrapperFeature.hpp>

#include "Player.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::MediaControl
{
	//! \brief Feature bound to a Player.
	class PlayerControl :
		public Xr::Widgets::Features::WrapperFeature<std::shared_ptr<Player>, Xr::Widgets::Containers::LinearContainer>
	{
		public:
			PlayerControl();
			PlayerControl(std::shared_ptr<Xr::Sources::Source<std::shared_ptr<Player>>> source);
	};
}

#endif
