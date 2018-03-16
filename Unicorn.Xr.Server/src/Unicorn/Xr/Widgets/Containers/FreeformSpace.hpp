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

	/*!
		\brief A 3D spatial container where the Widgets' Poses are set by the programmer (or user).

		The size of each Widget can be controlled with one of these modes:
			* Preferred
			* Manual
			* User-Controlled
	*/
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
