#ifndef Unicorn_Sdk_Simulator_Mockups_VrGame_VrGameLayer_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrGame_VrGameLayer_hpp

#include <Unicorn/Xr/Layers/OgreVrLayer.hpp>

#include "World.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::VrGame
{
	class VrGameLayer :
		public Xr::Layers::OgreVrLayer
	{
		public:
			VrGameLayer();
		private:
			std::unique_ptr<World> mWorld;

			VrGameLayer(std::unique_ptr<World> world);
	};
}

#endif
