#ifndef Unicorn_Sdk_Simulator_Mockups_VrGame_VrGameLayer_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrGame_VrGameLayer_hpp

#include <Unicorn/Xr/Layers/OgreVrLayer.hpp>

#include "World.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::VrGame
{
	//! \brief A Layer where the mockup sword duel game environment is.
	class VrGameLayer :
		public Xr::Layers::OgreVrLayer
	{
		public:
			VrGameLayer(std::shared_ptr<World> world);
		private:
			std::shared_ptr<World> mWorld;
	};
}

#endif
