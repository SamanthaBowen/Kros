#ifndef Unicorn_Xr_Widgets_Containers_FreeformSpaceContainer_hpp
#define Unicorn_Xr_Widgets_Containers_FreeformSpaceContainer_hpp

#include "SpaceContainer.hpp"
#include "detail/FreeformContainer.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	namespace detail
	{
		extern template class FreeformContainer<SpaceContainer>;
	}

	/*!
		\brief A 3D spatial container where the Widgets' Poses are set by the programmer (or user).
	*/
	class FreeformSpaceContainer :
		public detail::FreeformContainer<SpaceContainer>
	{
		public:
			FreeformSpaceContainer();
			FreeformSpaceContainer(const Utils::Text::utf8 &name);
	};
}

#endif
