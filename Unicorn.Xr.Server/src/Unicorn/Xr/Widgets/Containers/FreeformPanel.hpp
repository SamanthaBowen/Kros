#ifndef Unicorn_Xr_Widgets_Containers_FreeformPanel_hpp
#define Unicorn_Xr_Widgets_Containers_FreeformPanel_hpp

#include "Panel.hpp"
#include "detail/FreeformContainer.hpp"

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
		extern template class FreeformContainer<Panel>;
	}

	class FreeformPanel :
		public detail::FreeformContainer<Panel>
	{
		public:
			FreeformPanel();
			FreeformPanel(const Utils::Text::utf8 &name);
	};
}
}
}
}

#endif
