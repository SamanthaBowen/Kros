#ifndef Unicorn_Xr_Widgets_detail_Framing_Face_hpp
#define Unicorn_Xr_Widgets_detail_Framing_Face_hpp

#include <memory>

#include "Unicorn/Xr/detail/Parts/InsideOutCube.hpp"
#include "Unicorn/Xr/detail/Parts/Cube.hpp"

#include "Axis.hpp"
#include "FramePiece.hpp"

namespace Unicorn::Xr::Widgets::detail::Framing
{
	class Corner;
	class Edge;

	class Face :
		public FramePiece
	{
		public:
			Face(Axis axis, bool position);

			virtual void SetMode(Mode mode) override;
			void SetIsHighlighted(bool isHighlighted);

			boost::qvm::vec<Geometry::Length, 2> GetWidthAndHeight() const;
			void SetWidthAndHeight(const boost::qvm::vec<Geometry::Length, 2> &widthAndHeight);
			void SetWidthAndHeight(Geometry::Length width, Geometry::Length height);
		protected:
			virtual void HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched) override;
		private:
			struct
			{
				Axis Axis;
				bool Position;
			}
			mPosition;
			
			Mode mMode;
			bool mIsHighlightedSpecified;
			std::unique_ptr<Xr::detail::Parts::InsideOutCube> mInner;
			std::unique_ptr<Xr::detail::Parts::Cube> mOuter;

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

			void UpdateModel();
			void UpdatePartsPositions();
			void UpdateHighlighted();
	};

	inline void Face::SetWidthAndHeight(Geometry::Length width, Geometry::Length height)
	{
		SetWidthAndHeight({ width, height });
	}
}

#include "Corner.hpp"
#include "Edge.hpp"

#endif
