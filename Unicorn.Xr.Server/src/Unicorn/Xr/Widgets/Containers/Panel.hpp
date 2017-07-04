#ifndef Unicorn_Xr_Widgets_Containers_Panel_hpp
#define Unicorn_Xr_Widgets_Containers_Panel_hpp

#include <memory>

#include "Container.hpp"
#include "Unicorn/Xr/Widgets/Layouts/Area/AreaLayout.hpp"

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
			Panel();

			std::shared_ptr<const Layouts::AreaLayout> GetLayout() const;
			void SetLayout(std::shared_ptr<Layouts::AreaLayout> layout);
		private:
			virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &inner) override;
	};
}
}
}
}

#endif
