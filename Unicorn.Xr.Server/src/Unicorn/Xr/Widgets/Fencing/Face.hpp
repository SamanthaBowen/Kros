#ifndef Unicorn_Xr_Widgets_Fencing_Face_hpp
#define Unicorn_Xr_Widgets_Fencing_Face_hpp

#include <memory>

#include "Unicorn/Xr/detail/Parts/Plane.hpp"

#include "../Widget.hpp"
#include "GrabbableFencePiece.hpp"

namespace Unicorn::Xr::Widgets::Fencing
{
	class Corner;
	class Edge;

	class Face :
		public GrabbableFencePiece
	{
		public:
			Face();

			boost::qvm::vec<Geometry::Length, 2> GetWidthAndHeight() const;
			void SetWidthAndHeight(const boost::qvm::vec<Geometry::Length, 2> &widthAndHeight);
			void SetWidthAndHeight(Geometry::Length width, Geometry::Length height);
		private:
			std::unique_ptr<detail::Parts::Plane> mPlane;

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

			virtual void HandleThemeChanged() override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
	};

	inline void Face::SetWidthAndHeight(Geometry::Length width, Geometry::Length height)
	{
		SetWidthAndHeight({ width, height });
	}
}

#include "Corner.hpp"
#include "Edge.hpp"

#endif
