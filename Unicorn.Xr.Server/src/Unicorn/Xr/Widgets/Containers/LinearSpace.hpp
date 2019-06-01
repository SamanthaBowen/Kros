#ifndef Unicorn_Xr_Widgets_Containers_LinearSpaceContainer_hpp
#define Unicorn_Xr_Widgets_Containers_LinearSpaceContainer_hpp

#include <unordered_map>
#include <vector>

#include "SpaceContainer.hpp"
#include "Unicorn/Xr/Flow/ContentLinearPosition.hpp"
#include "detail/LinearContainer.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	namespace detail
	{
		extern template class LinearContainer<SpaceContainer>;
	}

	// TODO: Rename to LinearSpaceContainer

	/*!
		\brief A 3D spatial container where the Widgets are arranged along a set direction.
	*/
	class LinearSpace :
		public detail::LinearContainer<SpaceContainer>
	{
		public:
			LinearSpace
			(
				const Utils::Text::utf8 &name,
				Flow::ContentDirection direction = Flow::ContentDirection::NextLine,
				Flow::ContentLinearPosition gravity = Flow::ContentLinearPosition::Start
			);

			LinearSpace
			(
				Flow::ContentDirection direction = Flow::ContentDirection::NextLine,
				Flow::ContentLinearPosition gravity = Flow::ContentLinearPosition::Start
			);
	};
}

#endif
