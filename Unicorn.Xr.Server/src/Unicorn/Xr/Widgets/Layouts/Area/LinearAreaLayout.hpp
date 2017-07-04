#ifndef Unicorn_Xr_Widgets_Layouts_Area_LinearAreaLayout_hpp
#define Unicorn_Xr_Widgets_Layouts_Area_LinearAreaLayout_hpp

#include "AreaLayout.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Widgets/Layouts/Volume/LinearVolumeLayout.hpp"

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
	class LinearAreaLayout :
		public AreaLayout
	{
		public:
			LinearAreaLayout(Flow::ContentDirection direction);

			virtual bool GetAllowUserMovement() const override;
			virtual bool GetAllowUserResizing() const override;

			Flow::ContentDirection GetDirection() const;

			virtual Arrangement ArrangeAll(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container) const override;
			virtual Arrangement ArrangeAdded(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> addedWidget) const override;
			virtual Arrangement ArrangeMoved(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> movedWidget) const override;
			virtual Arrangement ArrangeRemoved(std::shared_ptr<Unicorn::Xr::Widgets::Containers::Container> container, std::shared_ptr<Unicorn::Xr::Widgets::Widget> removedWidget) const override;
		private:
			Volume::LinearVolumeLayout mVolumeLayout;
	};
}
}
}
}
}

#endif
