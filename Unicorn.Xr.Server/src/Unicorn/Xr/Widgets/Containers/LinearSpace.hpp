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

		Arrangement Behavior:
			Resize: UpdateArrangement()
			Widget Add/Remove: UpdateSizeSpecs(widget); UpdateArrangement()
			Widget Size Specs Change: UpdateWidgetSize(widget)
			Widget Grabbed Move/Resize: UpdateArrangement()
			Widget Ungrabbed Move/Resize: Not Auto Sized -> UpdateSizeSpecs(widget); UpdateArrangement()
			Widget Release: UpdateSizeSpecs(widget); UpdateArrangement()
			Widget Auto Sized Disabled: Limit to Manual or User-Controlled for Each Axis

			UpdateSizeSpecs: Update Size Specs with Change in Widget
			UpdateArrangement: Arrange All Ungrabbed Widgets
			UpdateWidgetSize: Auto Size Widget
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
