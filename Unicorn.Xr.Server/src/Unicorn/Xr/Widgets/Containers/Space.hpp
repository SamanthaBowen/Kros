#ifndef Unicorn_Xr_Widgets_Containers_Space_hpp
#define Unicorn_Xr_Widgets_Containers_Space_hpp

#include <memory>

#include "Container.hpp"
#include "../Layouts/VolumeLayout.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class Space :
		public Container
	{
		public:
			Space();

			std::shared_ptr<const Layouts::VolumeLayout> GetLayout() const;
			void SetLayout(std::shared_ptr<Layouts::VolumeLayout> layout);
	};
}
}
}
}

#endif
