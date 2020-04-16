#ifndef Unicorn_Sdk_Simulator_Playgrounds_PoseSign_hpp
#define Unicorn_Sdk_Simulator_Playgrounds_PoseSign_hpp

#include <Unicorn/Xr/Widgets/Features/Label.hpp>

namespace Unicorn::Xr::Tests
{
	class PoseSign :
		public Xr::Widgets::Features::Label
	{
		public:
			PoseSign(Xr::Geometry::Space space);
			PoseSign(Xr::Geometry::Space space, const std::shared_ptr<Xr::Entity> &trackedEntity);

			~PoseSign();
		private:
			std::shared_ptr<Xr::Entity> mTrackedEntity;
	};
}

#endif
