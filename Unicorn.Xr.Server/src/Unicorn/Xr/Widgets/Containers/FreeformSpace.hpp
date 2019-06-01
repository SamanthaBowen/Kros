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

	// TODO: Rename to FreeformSpaceContainer

	/*!
		\brief A 3D spatial container where the Widgets' Poses are set by the programmer (or user).
	*/
	class FreeformSpace :
		public detail::FreeformContainer<SpaceContainer>
	{
		public:
			FreeformSpace();
			FreeformSpace(const Utils::Text::utf8 &name);
	};
}

#endif
