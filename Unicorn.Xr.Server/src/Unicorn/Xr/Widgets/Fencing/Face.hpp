#ifndef Unicorn_Xr_Widgets_Fencing_Face_hpp
#define Unicorn_Xr_Widgets_Fencing_Face_hpp

#include <memory>

#include "Unicorn/Xr/detail/Parts/Plane.hpp"

#include "../Widget.hpp"
#include "FencePiece.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Fencing
{
	class Corner;
	class Edge;

	class Face :
		public FencePiece
	{
		public:
			Face();

			boost::qvm::vec<double, 2> GetWidthAndHeight() const;
			void SetWidthAndHeight(const boost::qvm::vec<double, 2> &widthAndHeight);
		private:
			std::shared_ptr<detail::Parts::Plane> mPlane;

			/*
			std::weak_ptr<Corner> mCornerX0Y0;
			std::weak_ptr<Corner> mCornerX0Y1;
			std::weak_ptr<Corner> mCornerX1Y0;
			std::weak_ptr<Corner> mCornerX1Y1;

			std::weak_ptr<Corner> mEdgeX0;
			std::weak_ptr<Corner> mEdgeX1;
			std::weak_ptr<Corner> mEdgeY0;
			std::weak_ptr<Corner> mEdgeY1;
			*/
	};
}
}
}
}

#include "Corner.hpp"
#include "Edge.hpp"

#endif
