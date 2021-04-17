#ifndef Kros_XrUi_TextSelectionSpan_hpp
#define Kros_XrUi_TextSelectionSpan_hpp

#include "Kros/XrUi/detail/Parts/Plane.hpp"

#include "SimpleUiElement.hpp"

namespace Kros::XrUi
{
	class TextSelection;

	//! \brief A contiguous piece of the TextSelection.
	class TextSelectionSpan :
		public SimpleUiElement
	{
		friend TextSelection;

		public:
			TextSelectionSpan();
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			std::unique_ptr<XrUi::detail::Parts::Plane>
				mPlaneX0, mPlaneX1,
				mPlaneY0, mPlaneY1,
				mPlaneZ0, mPlaneZ1;
	};
}

#endif
