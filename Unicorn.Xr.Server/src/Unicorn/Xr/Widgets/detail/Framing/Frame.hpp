#include "Unicorn/Xr/Widgets/Widget.hpp"

#ifndef Unicorn_Xr_Widgets_detail_Framing_Frame_hpp
#define Unicorn_Xr_Widgets_detail_Framing_Frame_hpp

#include <optional>

#include "FramePiece.hpp"
#include "Corner.hpp"
#include "Edge.hpp"
#include "Face.hpp"

namespace Unicorn::Xr::Widgets::detail::Framing
{
	class Frame :
		public Widget
	{
		public:
			Frame();

			void SetIsHighlighted(bool isHighlighted);
			std::optional<boost::qvm::vec<bool, 3>> GetCornerInfo(Entity *corner) const;

			template <typename Func>
			boost::signals2::connection AddPieceGrabChangedHandler(Func &&func) { return mPieceGrabChanged.connect(func); }

			bool GetFenceIsBeingTouched();

			template <typename Func>
			boost::signals2::connection AddFenceIsBeingTouchedChangedHandler(Func &&func) { return mFenceIsTouchedChanged.connect(func); }
		private:
			std::unique_ptr<Corner>
				mCornerX0Y0Z0, mCornerX0Y0Z1, mCornerX0Y1Z0, mCornerX0Y1Z1,
				mCornerX1Y0Z0, mCornerX1Y0Z1, mCornerX1Y1Z0, mCornerX1Y1Z1;

			std::unique_ptr<Edge>
				mEdgeX0b00, mEdgeX0b01, mEdgeX0b10, mEdgeX0b11,
				mEdgeY0b00, mEdgeY0b01, mEdgeY0b10, mEdgeY0b11,
				mEdgeZ0b00, mEdgeZ0b01, mEdgeZ0b10, mEdgeZ0b11;

			std::unique_ptr<Face>
				mFaceX0, mFaceX1,
				mFaceY0, mFaceY1,
				mFaceZ0, mFaceZ1;

			boost::signals2::signal<void(std::shared_ptr<Gestures::Grab> grab, bool grabbed)> mPieceGrabChanged;
			boost::signals2::signal<void(bool oldFenceIsTouched, bool newFenceIsTouched)> mFenceIsTouchedChanged;
			size_t mFenceTouchCount;

			virtual void HandleThemeChanged() override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			void HandlePieceIsTouchedChanged(bool oldPieceIsTouched, bool newPieceIsTouched);

			void UpdateFence();

			std::unique_ptr<Corner> AddCornerUnowned();
			std::unique_ptr<Edge> AddEdgeUnowned();
			std::unique_ptr<Face> AddFaceUnowned();
	};
}

#endif
