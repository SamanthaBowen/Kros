#ifndef Unicorn_Xr_Widgets_RulerEdge_hpp
#define Unicorn_Xr_Widgets_RulerEdge_hpp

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
		class RulerEnd;
		class RulerEdge;

		struct RulerInfo
		{
			std::shared_ptr<RulerEdge> Edge;
			std::shared_ptr<RulerEnd> End0;
			std::shared_ptr<RulerEnd> End1;
		};

		// TODO: Ruler Entity
		// TODO: Movable Ruler
		// TODO: Movable Ruler Ends

		class RulerEdge :
			public Widget
		{
			public:
				static RulerInfo CreateRuler();

				std::pair<std::shared_ptr<RulerEnd>, std::shared_ptr<RulerEnd>> GetEnds();
			protected:
				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				virtual void HandleThemeChanged() override;
			private:
				std::shared_ptr<detail::Basics::Cube> mCube;

				std::weak_ptr<RulerEnd> mEnd0;
				std::weak_ptr<RulerEnd> mEnd1;

				RulerEdge(const std::shared_ptr<RulerEnd> &end0, const std::shared_ptr<RulerEnd> &end1);

				void Update();
		};
	}
}
}

#endif
