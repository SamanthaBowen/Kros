#ifndef Unicorn_Xr_Widgets_RulerEnd_hpp
#define Unicorn_Xr_Widgets_RulerEnd_hpp

#include "Unicorn/Xr/detail/Parts/Cube.hpp"

#include "Widget.hpp"

namespace Unicorn::Xr::Widgets
{
	class RulerEdge;

	//! \brief End point of debug ruler.
	class RulerEnd :
		public Widget
	{
		friend class Widgets::RulerEdge;

		public:
			RulerEnd *GetOpposite();
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;

			RulerEnd *mOpposite;

			RulerEnd();
	};
}

#endif
