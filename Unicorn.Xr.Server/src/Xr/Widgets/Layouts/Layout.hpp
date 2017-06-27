#ifndef Unicorn_Xr_Widgets_Layouts_Layout_hpp
#define Unicorn_Xr_Widgets_Layouts_Layout_hpp

#include <unordered_map>

#include "../../Geometry/Box.hpp"
#include "../Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	namespace Containers
	{
		class Container;
	}

	namespace Layouts
	{
		class Layout
		{
			public:
				using Arrangement = std::unordered_map<std::shared_ptr<Unicorn::Xr::Widgets::Widget>, Unicorn::Xr::Geometry::Box>;

				virtual ~Layout() = default;

				virtual bool GetAllowUserMovement() const = 0;
				virtual bool GetAllowUserResizing() const = 0;

				virtual Arrangement ArrangeAll(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container) const = 0;
				virtual Arrangement ArrangeAdded(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> addedWidget) const = 0;
				virtual Arrangement ArrangeRemoved(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> removedWidget) const = 0;
		};
	}
}
}
}

#endif
