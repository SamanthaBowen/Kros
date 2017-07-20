#ifndef Unicorn_Xr_Widgets_Containers_Container2_hpp
#define Unicorn_Xr_Widgets_Containers_Container2_hpp
// TODO: Rename to Container.

#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	// TODO: Rename to Container.
	class Container2 :
		public Widget
	{
		public:
			// TODO: auto GetWidgets();
		protected:
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			virtual void HandleThemeChanged() override;

			bool GetAllowUserArrangement() const;
			void SetAllowUserArrangement(bool allowUserArrangement);
		private:
			boost::signals2::signal<void (const std::shared_ptr<Widget> &)> mWidgetAdded;
			boost::signals2::signal<void (const std::shared_ptr<Widget> &)> mWidgetRemoved;

			// TODO: virtual void HandleCompartmentGrabbed(const std::shared_ptr<Widget> &widget) {}
			// TODO: virtual void HandleCompartmentUserMoved(const std::shared_ptr<Widget> &widget) {}
			// TODO: virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) {}
	};
}
}
}
}

#endif
