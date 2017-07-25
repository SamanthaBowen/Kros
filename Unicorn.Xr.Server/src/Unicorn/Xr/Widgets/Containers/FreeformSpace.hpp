#ifndef Unicorn_Xr_Widgets_Containers_FreeformSpace_hpp
#define Unicorn_Xr_Widgets_Containers_FreeformSpace_hpp

#include "Container2.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class FreeformSpace :
		public Container2
	{
		public:
			FreeformSpace();
			FreeformSpace(const Utils::Text::utf8 &name);

			void AddWidget(const std::shared_ptr<Widget> &widget, bool keepBox = false);
			void AddWidget(const std::shared_ptr<Widget> &widget, const Geometry::Box &box);
			void RemoveWidget(const std::shared_ptr<Widget> &widget);
		protected:
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
		private:
			virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &widget) const override;
			virtual void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment) override;
			virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) override;
	};
}
}
}
}

#endif
