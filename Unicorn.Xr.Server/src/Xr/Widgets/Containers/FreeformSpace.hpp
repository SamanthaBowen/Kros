#ifndef Unicorn_Xr_Widgets_Containers_FreeformSpace_hpp
#define Unicorn_Xr_Widgets_Containers_FreeformSpace_hpp

#include "Space.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class FreeformSpace :
		public Space
	{
		protected:
			virtual void HandleWidgetAdd(std::shared_ptr<Widget> widget) override;
			virtual void HandleWidgetRemove(std::shared_ptr<Widget> widget) override;
	};
}
}
}
}

#endif
