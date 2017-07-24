#ifndef Unicorn_Xr_Widgets_Containers_FreeformSpace_hpp
#define Unicorn_Xr_Widgets_Containers_FreeformSpace_hpp

#include "Container2.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class FreeformSpace :
		public Container2
	{
		public:
			void AddWidget(const std::shared_ptr<Widget> &widget, bool keepBox = false);
			void AddWidget(const std::shared_ptr<Widget> &widget, const Geometry::Box &box);
			void RemoveWidget(const std::shared_ptr<Widget> &widget);
	};
}
}
}
}

#endif
