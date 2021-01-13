#ifndef Kros_XrUi_Widgets_detail_Framing_Corner_hpp
#define Kros_XrUi_Widgets_detail_Framing_Corner_hpp

#include <memory>

#include "Kros/XrUi/detail/Parts/Cube.hpp"

#include "FramePiece.hpp"

namespace Kros::XrUi::Widgets::detail::Framing
{
	class Edge;
	class Face;

	class Corner :
		public FramePiece
	{
		public:
			Corner(boost::qvm::vec<bool, 3> position);

			virtual Mode GetMode() const override;
			virtual void SetMode(Mode mode) override;
			void SetIsHighlighted(bool isHighlighted);
		protected:
			virtual void HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched) override;
		private:
			boost::qvm::vec<bool, 3> mPosition;
			Mode mMode;
			bool mIsHighlightedSpecified;
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;

			/*
			std::weak_ptr<Edge> mEdgeX;
			std::weak_ptr<Edge> mEdgeY;
			std::weak_ptr<Edge> mEdgeZ;

			std::weak_ptr<Face> mFaceXY;
			std::weak_ptr<Face> mFaceYZ;
			std::weak_ptr<Face> mFaceZX;
			*/

			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

			void UpdateModel();
			void UpdateParts();
			void UpdateMaterial();
	};
}

#include "Edge.hpp"
#include "Face.hpp"

#endif
