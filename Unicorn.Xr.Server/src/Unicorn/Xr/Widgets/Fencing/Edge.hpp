#ifndef Unicorn_Xr_Widgets_Fencing_Edge_hpp
#define Unicorn_Xr_Widgets_Fencing_Edge_hpp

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
	class Corner;
	class Face;

	class Edge :
		public GrabbableFencePiece
	{
		public:
			Edge();

			Geometry::Length GetLength() const;
			void SetLength(Geometry::Length length);

			virtual bool GetTouchTargetable() const override;
			void SetHighlighted(bool highlighted);
		protected:
			virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch) override;
			virtual void HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch) override;
		private:
			bool mHighlightedExternally;
			bool mHighlightedInternally;
			std::shared_ptr<detail::Parts::Cube> mCube;

			/*
			std::weak_ptr<Corner> mCornerX0;
			std::weak_ptr<Corner> mCornerX1;

			std::weak_ptr<Face> mFaceY0;
			std::weak_ptr<Face> mFaceY1;
			*/

			void UpdateHighlighted();
	};
}
}
}
}

#include "Corner.hpp"
#include "Face.hpp"

#endif
