#ifndef Unicorn_Xr_Tests_Playground_hpp
#define Unicorn_Xr_Tests_Playground_hpp

#include "../Entity.hpp"
//#include "../Viewers/SimulatorViewer.hpp"

namespace Unicorn
{
	namespace Xr
	{
		namespace Viewers
		{
			class SimulatorViewer;
		}

		namespace Tests
		{
			class Playground :
				public Entity
			{
				public:
					Playground(std::shared_ptr<Viewers::SimulatorViewer> viewer);
			};
		}
	}
}

#endif
