#ifndef Unicorn_Sdk_Simulator_Viewers_OpenxrViewer_hpp
#define Unicorn_Sdk_Simulator_Viewers_OpenxrViewer_hpp

#include "SimulatorViewer.hpp"

namespace vr
{
	class IVRSystem;
	class IVRCompositor;
	struct Texture_t;
	struct VREvent_t;
}

namespace Unicorn::Sdk::Simulator::Viewers
{
	class OpenxrViewer :
		public SimulatorViewer
	{
		public:
			OpenxrViewer
			(
				Ogre::RenderWindow *monoWindow,
				Xr::Geolocation::Earth *earth
			);
			virtual ~OpenxrViewer() override;

			virtual void Update() override;
			virtual double GetAverageFps() override;
			virtual double GetArPossibleFps() override;
			virtual double GetArActualFps() override;
			virtual Duration GetArLatency() override;
		private:
			void InitializeOgre();
	};
}

#endif
