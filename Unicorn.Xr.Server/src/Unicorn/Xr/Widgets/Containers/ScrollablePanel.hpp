#ifndef Unicorn_Xr_Widgets_Containers_ScrollablePanel_hpp
#define Unicorn_Xr_Widgets_Containers_ScrollablePanel_hpp

#include "Panel.hpp"
#include "detail/ScrollableContainer.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	namespace detail
	{
		extern template class ScrollableContainer<Panel>;
	}

	class ScrollablePanel :
		public detail::ScrollableContainer<Panel>
	{
		public:
			ScrollablePanel();
			ScrollablePanel(const Utils::Text::utf8 &name);

			boost::qvm::vec<Geometry::Length, 2> GetScrollPosition() const;
			void SetScrollPosition(const boost::qvm::vec<Geometry::Length, 2> &scrollPosition);
			boost::qvm::vec<Geometry::Length, 2> GetScrollWindowSize() const;
			boost::qvm::vec<Geometry::Length, 2> GetScrollContentSize() const;

			template <typename H>
			boost::signals2::connection AddScrollPositionChangedHandler(H &&handler)
			{
				return
					detail::ScrollableContainer<Panel>::AddScrollPositionChangedHandler
					(
						[handler {std::forward<H>(handler)}](auto &&o, auto &&n)
						{
							handler(boost::qvm::XY(o), boost::qvm::XY(n));
						}
					);
			}
	};
}
}
}
}

#endif
