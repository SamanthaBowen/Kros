#ifndef Unicorn_Xr_Widgets_Containers_FreeformPanel_hpp
#define Unicorn_Xr_Widgets_Containers_FreeformPanel_hpp

#include "Panel2.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class FreeformPanel :
		public Panel2
	{
		public:
			FreeformPanel();
			FreeformPanel(const Utils::Text::utf8 &name);

			void AddWidget(const std::shared_ptr<Widget> &widget, bool keepBox = false);
			void AddWidget(const std::shared_ptr<Widget> &widget, const Geometry::Box &box);
			void RemoveWidget(const std::shared_ptr<Widget> &widget);
		protected:
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
		private:
			virtual void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment) override;
			virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) override;
	};
}
}
}
}

#endif
