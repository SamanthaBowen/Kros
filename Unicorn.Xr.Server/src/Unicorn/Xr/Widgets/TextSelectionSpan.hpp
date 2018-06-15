#ifndef Unicorn_Xr_Widgets_TextSelectionSpan_hpp
#define Unicorn_Xr_Widgets_TextSelectionSpan_hpp

#include "Widget.hpp"
#include "Unicorn/Xr/detail/Parts/Plane.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TextSelectionSpan :
		public Widget
	{
		public:
			TextSelectionSpan();
		protected:
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
		private:
			std::shared_ptr<detail::Parts::Plane>
				mPlaneX0, mPlaneX1,
				mPlaneY0, mPlaneY1,
				mPlaneZ0, mPlaneZ1;
	};
}
}
}


#endif
