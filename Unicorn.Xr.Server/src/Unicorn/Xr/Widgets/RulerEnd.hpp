#ifndef Unicorn_Xr_Widgets_RulerEnd_hpp
#define Unicorn_Xr_Widgets_RulerEnd_hpp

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
		class RulerEdge;

		class RulerEnd :
			public Widget
		{
			friend class Widgets::RulerEdge;

			public:
				std::shared_ptr<RulerEnd> GetOpposite();
			protected:
				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
				virtual void HandleThemeChanged() override;
			private:
				std::shared_ptr<detail::Parts::Cube> mCube;

				std::weak_ptr<RulerEnd> mOpposite;

				RulerEnd();
		};
	}
}
}

#endif
