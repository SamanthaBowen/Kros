#ifndef Kros_Sdk_Simulator_Mockups_MediaControl_PlayerControl_hpp
#define Kros_Sdk_Simulator_Mockups_MediaControl_PlayerControl_hpp

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/WrapperFeature.hpp>

#include "Player.hpp"

namespace Kros::Sdk::Simulator::Mockups::MediaControl
{
	//! \brief Feature bound to a Player.
	class PlayerControl :
		public XrUi::Widgets::Features::WrapperFeature<std::shared_ptr<Player>, XrUi::Widgets::Containers::LinearContainer>
	{
		public:
			PlayerControl();
			PlayerControl(std::shared_ptr<XrUi::Sources::Source<std::shared_ptr<Player>>> source);
	};
}

#endif
