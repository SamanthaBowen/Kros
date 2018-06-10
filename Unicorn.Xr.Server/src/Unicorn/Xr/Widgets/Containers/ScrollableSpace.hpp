#ifndef Unicorn_Xr_Widgets_Containers_ScrollableSpace_hpp
#define Unicorn_Xr_Widgets_Containers_ScrollableSpace_hpp

#include "Space.hpp"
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
		extern template class ScrollableContainer<Space>;
	}

	class ScrollableSpace :
		public detail::ScrollableContainer<Space>
	{
		public:
			ScrollableSpace();
			ScrollableSpace(const Utils::Text::utf8 &name);

			using detail::ScrollableContainer<Space>::GetScrollPosition;
			using detail::ScrollableContainer<Space>::SetScrollPosition;
			using detail::ScrollableContainer<Space>::GetScrollWindowSize;
			using detail::ScrollableContainer<Space>::GetScrollContentSize;
			using detail::ScrollableContainer<Space>::AddScrollPositionChangedHandler;

			using detail::ScrollableContainer<Space>::GetTertiaryScrollBarVisibility;
			using detail::ScrollableContainer<Space>::SetTertiaryScrollBarVisibility;
	};
}
}
}
}

#endif
