#ifndef Unicorn_Xr_Widgets_Fencing_Corner_hpp
#define Unicorn_Xr_Widgets_Fencing_Corner_hpp

#include <memory>

#include "Unicorn/Xr/detail/Parts/Cube.hpp"

#include "../Widget.hpp"
#include "GrabbableFencePiece.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Fencing
{
	class Edge;
	class Face;

	class Corner :
		public GrabbableFencePiece
	{
		public:
			Corner();

			virtual bool GetTouchTargetable() const override;
			void SetHighlighted(bool highlighted);
		protected:
			virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch) override;
			virtual void HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch) override;
		private:
			bool mHighlightedExternally;
			bool mHighlightedInternally;
			std::unique_ptr<detail::Parts::Cube> mCube;

			/*
			std::weak_ptr<Edge> mEdgeX;
			std::weak_ptr<Edge> mEdgeY;
			std::weak_ptr<Edge> mEdgeZ;

			std::weak_ptr<Face> mFaceXY;
			std::weak_ptr<Face> mFaceYZ;
			std::weak_ptr<Face> mFaceZX;
			*/

			virtual void HandleThemeChanged() override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;

			void UpdateHighlighted();
	};
}
}
}
}

#include "Edge.hpp"
#include "Face.hpp"

#endif
