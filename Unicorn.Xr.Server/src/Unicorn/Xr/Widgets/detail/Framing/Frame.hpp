#ifndef Unicorn_Xr_Widgets_detail_Framing_Frame_hpp
#define Unicorn_Xr_Widgets_detail_Framing_Frame_hpp

#include <optional>

#include "Axis.hpp"
#include "FramePiece.hpp"
#include "Corner.hpp"
#include "Edge.hpp"
#include "Face.hpp"

#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn::Xr::Widgets::detail::Framing
{
	class Frame :
		public Entity
	{
		public:
			Frame();

			void SetInnerSize(boost::qvm::vec<Geometry::Length, 3> innerSize);
			boost::qvm::vec<Geometry::Length, 3> GetSizeDelta();
            
			template <typename F>
			boost::signals2::connection AddSizeDeltaChangedHandler(F &&func)
			{ return mSizeDeltaChanged.connect(std::forward<F>(func)); }
			
			void SetSpecifiedStyle(const Styling::StyleSpec &style);
			
			void SetIsHighlighted(bool isHighlighted);
			std::optional<boost::qvm::vec<bool, 3>> GetCornerInfo(Entity *corner) const;

			template <typename Func>
			boost::signals2::connection AddPieceGrabChangedHandler(Func &&func) { return mPieceGrabChanged.connect(func); }

			bool GetFenceIsBeingTouched();

			template <typename Func>
			boost::signals2::connection AddFenceIsBeingTouchedChangedHandler(Func &&func) { return mFenceIsTouchedChanged.connect(func); }
		private:
			boost::qvm::vec<Geometry::Length, 3> mInnerSize;
			
			boost::signals2::signal
			<
				void
				(
					//const boost::qvm::vec<Geometry::Length, 3> &oldSizeDelta,
					const boost::qvm::vec<Geometry::Length, 3> & newSizeDelta
				)
			>
			mSizeDeltaChanged;
            
			std::unique_ptr<Corner>
				mCornerX0Y0Z0, mCornerX0Y0Z1, mCornerX0Y1Z0, mCornerX0Y1Z1,
				mCornerX1Y0Z0, mCornerX1Y0Z1, mCornerX1Y1Z0, mCornerX1Y1Z1;

			std::unique_ptr<Edge>
				mEdgeXaY0Z0, mEdgeXaY0Z1, mEdgeXaY1Z0, mEdgeXaY1Z1,
				mEdgeYaZ0X0, mEdgeYaZ0X1, mEdgeYaZ1X0, mEdgeYaZ1X1,
				mEdgeZaX0Y0, mEdgeZaX0Y1, mEdgeZaX1Y0, mEdgeZaX1Y1;

			std::unique_ptr<Face>
				mFaceX0, mFaceX1,
				mFaceY0, mFaceY1,
				mFaceZ0, mFaceZ1;

			boost::signals2::signal<void(std::shared_ptr<Gestures::Grab> grab, bool grabbed)> mPieceGrabChanged;
			boost::signals2::signal<void(bool oldFenceIsTouched, bool newFenceIsTouched)> mFenceIsTouchedChanged;
			size_t mFenceTouchCount;

			virtual void HandleThemeChanged() override;
			void HandlePieceIsTouchedChanged(bool oldPieceIsTouched, bool newPieceIsTouched);

			void UpdateFence();

			std::unique_ptr<Corner> AddCornerUnowned(boost::qvm::vec<bool, 3> position);
			std::unique_ptr<Edge> AddEdgeUnowned(Axis axis, boost::qvm::vec<bool, 2> position);
			std::unique_ptr<Face> AddFaceUnowned(Axis axis, bool position);
	};
}

#endif
