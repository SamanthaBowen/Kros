#ifndef Unicorn_Xr_Widgets_detail_Framing_Corner_hpp
#define Unicorn_Xr_Widgets_detail_Framing_Corner_hpp

#include <memory>

#include "Unicorn/Xr/detail/Parts/Cube.hpp"

#include "FramePiece.hpp"

namespace Unicorn::Xr::Widgets::detail::Framing
{
	class Edge;
	class Face;

	class Corner :
		public FramePiece
	{
		public:
			Corner(boost::qvm::vec<bool, 3> position);

			virtual void SetMode(Mode mode) override;
			void SetIsHighlighted(bool isHighlighted);
		protected:
			virtual void HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched) override;
		private:
			boost::qvm::vec<bool, 3> mPosition;
			Mode mMode;
			bool mIsHighlightedSpecified;
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;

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

			void UpdateModel();
			void UpdateCubePosition();
			void UpdateHighlighted();
	};
}

#include "Edge.hpp"
#include "Face.hpp"

#endif
