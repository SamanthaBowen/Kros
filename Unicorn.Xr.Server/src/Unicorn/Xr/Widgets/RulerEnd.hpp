#ifndef Unicorn_Xr_Widgets_RulerEnd_hpp
#define Unicorn_Xr_Widgets_RulerEnd_hpp

#include "Widget.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace detail
	{
	namespace Basics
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
				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				virtual void HandleThemeChanged() override;
			private:
				std::shared_ptr<detail::Basics::Cube> mCube;

				std::weak_ptr<RulerEnd> mOpposite;

				RulerEnd();
		};
	}
}
}

#endif
