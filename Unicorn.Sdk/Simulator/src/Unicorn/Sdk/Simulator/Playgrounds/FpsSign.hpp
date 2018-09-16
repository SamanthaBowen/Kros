#ifndef Unicorn_Sdk_Simulator_Playgrounds_FpsSign_hpp
#define Unicorn_Sdk_Simulator_Playgrounds_FpsSign_hpp

#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "Unicorn/Sdk/Simulator/Viewers/Viewer.hpp"

namespace Unicorn::Xr::Tests
{
	class FpsSign :
		public Xr::Widgets::Features::Label
	{
		public:
			FpsSign(const std::shared_ptr<Viewer> &viewer);
	};
}

#endif
