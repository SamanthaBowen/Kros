#ifndef Kros_Sdk_Simulator_Mockups_MediaPlayer_PlayerPanel_hpp
#define Kros_Sdk_Simulator_Mockups_MediaPlayer_PlayerPanel_hpp

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/WrapperFeature.hpp>

#include "../MediaControl/Player.hpp"

namespace Kros::Sdk::Simulator::Mockups::MediaPlayer
{
	//! \brief Feature bound to a Player.
	class PlayerPanel :
		public XrUi::Widgets::Features::WrapperFeature<std::shared_ptr<MediaControl::Player>, XrUi::Widgets::Containers::LinearContainer>
	{
		public:
			PlayerPanel();
			PlayerPanel(std::shared_ptr<MediaControl::Player> player);
			PlayerPanel(std::shared_ptr<XrUi::Sources::Source<std::shared_ptr<MediaControl::Player>>> source);
	};
}

#endif
