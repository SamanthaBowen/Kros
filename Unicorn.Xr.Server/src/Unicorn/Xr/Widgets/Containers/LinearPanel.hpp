#ifndef Unicorn_Xr_Widgets_Containers_LinearPanel_hpp
#define Unicorn_Xr_Widgets_Containers_LinearPanel_hpp

#include <unordered_map>
#include <vector>

#include "Panel.hpp"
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
		extern template class LinearContainer<Panel>;
	}

	class LinearPanel :
		public detail::LinearContainer<Panel>
	{
		public:
			LinearPanel(const Utils::Text::utf8 &name, Flow::ContentDirection direction = Flow::ContentDirection::NextLine);
			LinearPanel(Flow::ContentDirection direction = Flow::ContentDirection::NextLine);
	};
}
}
}
}

#endif
