#ifndef Unicorn_Xr_Widgets_TestWidget_hpp
#define Unicorn_Xr_Widgets_TestWidget_hpp

#include <memory>

#include "../Parts/Cube.hpp"
#include "Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TestWidget :
		public Widget
	{
		public:
			TestWidget();
		private:
			std::shared_ptr<Parts::Cube> mCube;

			virtual void HandlePointingStarted() override;
			virtual void HandlePointingEnded() override;
	};
}
}
}

#endif
