#ifndef Unicorn_Xr_Tests_FpsSign_hpp
#define Unicorn_Xr_Tests_FpsSign_hpp

#include "Unicorn/Xr/Viewers/SimulatorViewer.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"

namespace Unicorn
{
	namespace Xr
	{
		namespace Tests
		{
			class FpsSign :
				public Widgets::Features::Label
			{
				public:
					FpsSign(const std::shared_ptr<Viewers::SimulatorViewer> &viewer);
			};
		}
	}
}

#endif
