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
			std::unique_ptr<detail::Parts::Cube> mCube;

			/*
			Corner *mCornerX0;
			Corner *mCornerX1;

			Face *mFaceY0;
			Face *mFaceY1;
			*/

			virtual void HandleThemeChanged() override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;

			void UpdateHighlighted();
	};
}
}
}
}

#include "Corner.hpp"
#include "Face.hpp"

#endif
