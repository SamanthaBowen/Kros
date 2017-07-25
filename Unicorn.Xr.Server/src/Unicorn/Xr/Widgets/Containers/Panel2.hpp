#ifndef Unicorn_Xr_Widgets_Containers_Panel2_hpp
#define Unicorn_Xr_Widgets_Containers_Panel2_hpp
// TODO: Rename to Panel.

#include "Container2.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	// TODO: Rename to Panel.
	class Panel2 :
		public Container2
	{
		public:
			Panel2(const Utils::Text::utf8 &name);
		private:
			virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &widget) const override;
	};
}
}
}
}

#endif
