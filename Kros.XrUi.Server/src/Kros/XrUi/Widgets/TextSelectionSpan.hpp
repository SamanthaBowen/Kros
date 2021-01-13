#ifndef Unicorn_Xr_Widgets_TextSelectionSpan_hpp
#define Unicorn_Xr_Widgets_TextSelectionSpan_hpp

#include "Unicorn/Xr/detail/Parts/Plane.hpp"

#include "Widget.hpp"

namespace Unicorn::Xr::Widgets
{
	//! \brief A contiguous piece of the TextSelection.
	class TextSelectionSpan :
		public Widget
	{
		public:
			TextSelectionSpan();
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			std::unique_ptr<Xr::detail::Parts::Plane>
				mPlaneX0, mPlaneX1,
				mPlaneY0, mPlaneY1,
				mPlaneZ0, mPlaneZ1;
	};
}

#endif
