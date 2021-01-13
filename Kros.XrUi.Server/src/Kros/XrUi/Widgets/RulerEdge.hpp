#ifndef Kros_XrUi_Widgets_RulerEdge_hpp
#define Kros_XrUi_Widgets_RulerEdge_hpp

#include "Kros/XrUi/detail/Parts/Cube.hpp"

#include "Widget.hpp"
#include "RulerEnd.hpp"

namespace Kros::XrUi::Widgets
{
	// TODO: Ruler Entity
	// TODO: Movable Ruler
	// TODO: Movable Ruler Ends

	//! \brief Edge of debug ruler.
	class RulerEdge :
		public Widget
	{
		public:
			static std::unique_ptr<RulerEdge> CreateRuler();

			std::pair<RulerEnd*, RulerEnd*> GetEnds();
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;

			std::unique_ptr<RulerEnd> mEnd0;
			std::unique_ptr<RulerEnd> mEnd1;

			boost::signals2::scoped_connection mEnd0MovedConnection;
			boost::signals2::scoped_connection mEnd1MovedConnection;

			RulerEdge(std::unique_ptr<RulerEnd> &&end0, std::unique_ptr<RulerEnd> &&end1);

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;

			void Update();
	};
}

#endif
