#ifndef Unicorn_Xr_Widgets_Layouts_Area_FreeformAreaLayout_hpp
#define Unicorn_Xr_Widgets_Layouts_Area_FreeformAreaLayout_hpp

#include "AreaLayout.hpp"
#include "Unicorn/Xr/Widgets/Layouts/Volume/FreeformVolumeLayout.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Layouts
{
namespace Area
{
	class FreeformAreaLayout :
		public AreaLayout
	{
		public:
			virtual bool GetAllowUserMovement() const override;
			virtual bool GetAllowUserResizing() const override;

			virtual Arrangement ArrangeAll(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container) const override;
			virtual Arrangement ArrangeAdded(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> addedWidget) const override;
			virtual Arrangement ArrangeMoved(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> movedWidget) const override;
			virtual Arrangement ArrangeRemoved(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> removedWidget) const override;
		private:
			Volume::FreeformVolumeLayout mVolumeLayout;
	};
}
}
}
}
}

#endif
