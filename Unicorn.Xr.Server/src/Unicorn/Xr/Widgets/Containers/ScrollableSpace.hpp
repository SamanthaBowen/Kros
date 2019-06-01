#ifndef Unicorn_Xr_Widgets_Containers_ScrollableSpaceContainer_hpp
#define Unicorn_Xr_Widgets_Containers_ScrollableSpaceContainer_hpp

#include "SpaceContainer.hpp"
#include "detail/ScrollableContainer.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	namespace detail
	{
		extern template class ScrollableContainer<SpaceContainer>;
	}

	// TODO: Rename to ScrollableSpaceContainer
	class ScrollableSpace :
		public detail::ScrollableContainer<SpaceContainer>
	{
		public:
			ScrollableSpace();
			ScrollableSpace(const Utils::Text::utf8 &name);

			using detail::ScrollableContainer<SpaceContainer>::GetScrollPosition;
			using detail::ScrollableContainer<SpaceContainer>::SetScrollPosition;
			using detail::ScrollableContainer<SpaceContainer>::GetScrollWindowSize;
			using detail::ScrollableContainer<SpaceContainer>::GetScrollContentSize;
			using detail::ScrollableContainer<SpaceContainer>::AddScrollPositionChangedHandler;

			using detail::ScrollableContainer<SpaceContainer>::GetTertiaryScrollBarVisibility;
			using detail::ScrollableContainer<SpaceContainer>::SetTertiaryScrollBarVisibility;
	};
}

#endif
