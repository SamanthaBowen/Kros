#ifndef Kros_Sdk_Simulator_Mockups_VrGame_VrGameLayer_hpp
#define Kros_Sdk_Simulator_Mockups_VrGame_VrGameLayer_hpp

#include <Kros/XrUi/Layers/OgreVrLayer.hpp>

#include "World.hpp"

namespace Kros::Sdk::Simulator::Mockups::VrGame
{
	//! \brief A Layer where the mockup sword duel game environment is.
	class VrGameLayer :
		public XrUi::Layers::OgreVrLayer
	{
		public:
			VrGameLayer(std::shared_ptr<World> world);
		private:
			std::shared_ptr<World> mWorld;
	};
}

#endif
