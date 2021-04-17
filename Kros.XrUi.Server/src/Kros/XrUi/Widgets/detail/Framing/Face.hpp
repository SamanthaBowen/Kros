#ifndef Kros_XrUi_Widgets_detail_Framing_Face_hpp
#define Kros_XrUi_Widgets_detail_Framing_Face_hpp

#include <memory>

#include "Kros/XrUi/detail/Parts/InsideOutCube.hpp"
#include "Kros/XrUi/detail/Parts/Cube.hpp"

#include "Axis.hpp"
#include "FramePiece.hpp"

namespace Kros::XrUi::Widgets::detail::Framing
{
	class Corner;
	class Edge;

	class Face :
		public FramePiece
	{
		public:
			Face(Axis axis, bool position);

			virtual Mode GetMode() const override;
			virtual void SetMode(Mode mode) override;
			void SetIsHighlighted(bool isHighlighted);

			boost::qvm::vec<Geometry::Length, 2> GetWidthAndHeight() const;
			void SetWidthAndHeight(const boost::qvm::vec<Geometry::Length, 2> &widthAndHeight);
			void SetWidthAndHeight(Geometry::Length width, Geometry::Length height);
		protected:
			virtual void HandleIsBeingGrabbedChanged(bool oldIsGrabbed, bool newIsGrabbed) override;
		private:
			struct
			{
				Axis Axis;
				bool Position;
			}
			mPosition;
			
			boost::qvm::vec<Geometry::Length, 2> mSize;
			Mode mMode;
			bool mIsHighlightedSpecified;
			std::unique_ptr<XrUi::detail::Parts::InsideOutCube> mInner;
			std::unique_ptr<XrUi::detail::Parts::Cube> mOuter;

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

			Geometry::Length GetOuterThickness() const;

			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

			void UpdateModel();
			void UpdateParts();
			void UpdateMaterial();
	};

	inline void Face::SetWidthAndHeight(Geometry::Length width, Geometry::Length height)
	{
		SetWidthAndHeight({ width, height });
	}
}

#include "Corner.hpp"
#include "Edge.hpp"

#endif
