#ifndef Unicorn_Xr_Widgets_Fencing_Fence_hpp
#define Unicorn_Xr_Widgets_Fencing_Fence_hpp

#include <optional>

#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn::Xr::Widgets::Fencing
{
	class Corner;
	class Edge;
	class Face;
	class CubeFence;
	class SquareFence;

	class Fence :
		public Widget
	{
		friend CubeFence;
		friend SquareFence;

		public:
			virtual void SetIsHighlighted(bool isHighlighted) = 0;

			virtual std::optional<boost::qvm::vec<bool, 3>> GetCornerInfo(Entity *corner) const = 0;

			template <typename Func>
			boost::signals2::connection AddPieceGrabChangedHandler(Func &&func) { return mPieceGrabChanged.connect(func); }

			bool GetFenceIsBeingTouched();

			template <typename Func>
			boost::signals2::connection AddFenceIsBeingTouchedChangedHandler(Func &&func) { return mFenceIsTouchedChanged.connect(func); }
		protected:
			Fence(Utils::Text::utf8 name);
		private:
			boost::signals2::signal<void(std::shared_ptr<Gestures::Grab> grab, bool grabbed)> mPieceGrabChanged;
			boost::signals2::signal<void(bool oldFenceIsTouched, bool newFenceIsTouched)> mFenceIsTouchedChanged;
			size_t mFenceTouchCount;

			std::unique_ptr<Corner> AddCornerUnowned();
			std::unique_ptr<Edge> AddEdgeUnowned();
			std::unique_ptr<Face> AddFaceUnowned();

			void HandlePieceIsTouchedChanged(bool oldPieceIsTouched, bool newPieceIsTouched);
	};
}

#endif
