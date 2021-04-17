#ifndef Kros_XrUi_Widgets_detail_Framing_Edge_hpp
#define Kros_XrUi_Widgets_detail_Framing_Edge_hpp

#include <memory>

#include "Kros/XrUi/detail/Parts/Cube.hpp"

#include "Axis.hpp"
#include "FramePiece.hpp"

namespace Kros::XrUi::Widgets::detail::Framing
{
	class Corner;
	class Face;

	class Edge :
		public FramePiece
	{
		public:
			Edge(Axis axis, boost::qvm::vec<bool, 2> position);

			virtual Mode GetMode() const override;
			virtual void SetMode(Mode mode) override;
			void SetIsHighlighted(bool isHighlighted);

			Geometry::Length GetLength() const;
			void SetLength(Geometry::Length length);
		protected:
			virtual void HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched) override;
		private:
			struct
			{
				Axis Axis;
				boost::qvm::vec<bool, 2> Position;
			}
			mPosition;
			
			Geometry::Length mLength;
			Mode mMode;
			bool mIsHighlightedSpecified;
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;

			/*
			Corner *mCornerX0;
			Corner *mCornerX1;

			Face *mFaceY0;
			Face *mFaceY1;
			*/

			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

			void UpdateModel();
			void UpdateParts();
			void UpdateMaterial();
	};
}

#include "Corner.hpp"
#include "Face.hpp"

#endif
