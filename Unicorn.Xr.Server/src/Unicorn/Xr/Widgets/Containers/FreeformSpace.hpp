#ifndef Unicorn_Xr_Widgets_Containers_FreeformSpace_hpp
#define Unicorn_Xr_Widgets_Containers_FreeformSpace_hpp

#include "Space.hpp"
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
		extern template class FreeformContainer<Space>;
	}

	class FreeformSpace :
		public detail::FreeformContainer<Space>
	{
		public:
			FreeformSpace();
			FreeformSpace(const Utils::Text::utf8 &name);
	};
}
}
}
}

#endif
