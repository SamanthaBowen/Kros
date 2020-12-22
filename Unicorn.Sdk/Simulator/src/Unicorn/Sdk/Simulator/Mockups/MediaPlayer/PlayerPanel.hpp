#ifndef Unicorn_Sdk_Simulator_Mockups_MediaPlayer_PlayerPanel_hpp
#define Unicorn_Sdk_Simulator_Mockups_MediaPlayer_PlayerPanel_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/WrapperFeature.hpp>

#include "../MediaControl/Player.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::MediaPlayer
{
	//! \brief Feature bound to a Player.
	class PlayerPanel :
		public Xr::Widgets::Features::WrapperFeature<std::shared_ptr<MediaControl::Player>, Xr::Widgets::Containers::LinearContainer>
	{
		public:
			PlayerPanel();
			PlayerPanel(std::shared_ptr<MediaControl::Player> player);
			PlayerPanel(std::shared_ptr<Xr::Sources::Source<std::shared_ptr<MediaControl::Player>>> source);
	};
}

#endif
