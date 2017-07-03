#ifndef Unicorn_Xr_Widgets_Layouts_Layout_hpp
#define Unicorn_Xr_Widgets_Layouts_Layout_hpp

#include <unordered_map>

#include "Unicorn/Xr/Geometry/Box.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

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
				struct Suggestion
				{
					Unicorn::Xr::Geometry::Box Box;
					size_t Index;

					Suggestion(const Unicorn::Xr::Geometry::Box &box, size_t index) :
						Box(box),
						Index(index)
					{
					}
				};

				using Arrangement = std::unordered_map<std::shared_ptr<Unicorn::Xr::Widgets::Widget>, Suggestion>;

				virtual ~Layout() = default;

				virtual bool GetAllowUserMovement() const = 0;
				virtual bool GetAllowUserResizing() const = 0;

				virtual Arrangement ArrangeAll(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container) const = 0;
				virtual Arrangement ArrangeAdded(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> addedWidget) const = 0;
				virtual Arrangement ArrangeMoved(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> movedWidget) const = 0;
				virtual Arrangement ArrangeRemoved(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> removedWidget) const = 0;
		};
	}
}
}
}

#endif
