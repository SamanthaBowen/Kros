#ifndef Unicorn_Xr_Widgets_RulerEdge_hpp
#define Unicorn_Xr_Widgets_RulerEdge_hpp

#include "Widget.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace detail
	{
	namespace Parts
	{
		class Cube;
	}
	}

	namespace Widgets
	{
		class RulerEnd;
		class RulerEdge;

		// TODO: Ruler Entity
		// TODO: Movable Ruler
		// TODO: Movable Ruler Ends

		class RulerEdge :
			public Widget
		{
			public:
				static std::unique_ptr<RulerEdge> CreateRuler();

				std::pair<RulerEnd*, RulerEnd*> GetEnds();
			protected:
				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
				virtual void HandleThemeChanged() override;
			private:
				std::unique_ptr<detail::Parts::Cube> mCube;

				std::unique_ptr<RulerEnd> mEnd0;
				std::unique_ptr<RulerEnd> mEnd1;

				RulerEdge(std::unique_ptr<RulerEnd> &&end0, std::unique_ptr<RulerEnd> &&end1);

				void Update();
		};
	}
}
}

#endif
