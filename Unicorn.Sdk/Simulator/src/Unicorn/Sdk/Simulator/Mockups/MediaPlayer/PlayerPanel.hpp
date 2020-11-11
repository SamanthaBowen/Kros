#ifndef Unicorn_Sdk_Simulator_Mockups_MediaPlayer_PlayerPanel_hpp
#define Unicorn_Sdk_Simulator_Mockups_MediaPlayer_PlayerPanel_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Feature.hpp>

#include "Player.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::MediaPlayer
{
	//! \brief Feature bound to a Player.
	class PlayerPanel :
		public Xr::Widgets::Features::Feature<std::shared_ptr<Player>>
	{
		public:
			PlayerPanel();
		private:
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mPanel;

			virtual void HandleSizeChanged(const Xr::Geometry::Size &oldSize, const Xr::Geometry::Size &newSize) override;
	};
}

#endif
