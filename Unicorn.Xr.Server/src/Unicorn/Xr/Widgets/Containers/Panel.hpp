#ifndef Unicorn_Xr_Widgets_Containers_Panel_hpp
#define Unicorn_Xr_Widgets_Containers_Panel_hpp

#include "Container.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class Panel :
		public Container
	{
		public:
			Panel(const Utils::Text::utf8 &name);
		private:
			virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &widget) const override;
	};
}
}
}
}

#endif
