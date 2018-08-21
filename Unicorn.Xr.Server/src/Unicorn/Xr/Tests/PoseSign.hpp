#ifndef Unicorn_Xr_Tests_PoseSign_hpp
#define Unicorn_Xr_Tests_PoseSign_hpp

#include "Unicorn/Xr/Widgets/Features/Label.hpp"

namespace Unicorn::Xr::Tests
{
	class PoseSign :
		public Widgets::Features::Label
	{
		public:
			PoseSign();
			PoseSign(const std::shared_ptr<Entity> &trackedEntity);

			~PoseSign();
		private:
			std::shared_ptr<Entity> mTrackedEntity;
	};
}

#endif
