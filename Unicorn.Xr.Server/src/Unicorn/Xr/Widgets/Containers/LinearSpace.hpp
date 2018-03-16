#ifndef Unicorn_Xr_Widgets_Containers_LinearSpace_hpp
#define Unicorn_Xr_Widgets_Containers_LinearSpace_hpp

#include <unordered_map>
#include <vector>

#include "Space.hpp"
#include "Unicorn/Xr/Flow/ContentLinearPosition.hpp"
#include "detail/LinearContainer.hpp"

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
		extern template class LinearContainer<Space>;
	}

	/*!
		\brief A 3D spatial container where the Widgets are arranged along a set direction.

		The across component of the size of each Widget can be controlled with one of these modes:
			* Max
			* Preferred
			* Manual
			* User-Controlled

		The along component of the size of each Widget can be controlled with one of these modes:
			* Preferred
			* Max
			* Manual
			* Max User-Controlled
			* User-Controlled
	*/
	class LinearSpace :
		public detail::LinearContainer<Space>
	{
		public:
			LinearSpace(const Utils::Text::utf8 &name, Flow::ContentDirection direction = Flow::ContentDirection::NextLine);
			LinearSpace(Flow::ContentDirection direction = Flow::ContentDirection::NextLine);
	};
}
}
}
}

#endif
