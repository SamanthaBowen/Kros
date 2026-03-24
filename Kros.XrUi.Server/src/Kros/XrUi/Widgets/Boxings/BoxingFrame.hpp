/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Widgets_Boxings_BoxingFrame_hpp
#define Kros_XrUi_Widgets_Boxings_BoxingFrame_hpp

#include <optional>
#include <Kros/Utils/Geometry/Vec.hpp>

#include "detail/FramePiece.hpp"
#include "detail/Corner.hpp"
#include "detail/Edge.hpp"
#include "detail/Face.hpp"

#include "Kros/XrUi/StylableEntity.hpp"

namespace Kros::XrUi::Widgets
{
	class Boxing;

	class BoxingFrame :
		public StylableEntity
	{
		friend Boxing;

		public:
			BoxingFrame();
		private:
			boost::qvm::vec<Geometry::Length, 3> mInnerSize;
			
			/*
			std::unique_ptr<detail::Corner>
				mCornerX0Y0Z0, mCornerX0Y0Z1, mCornerX0Y1Z0, mCornerX0Y1Z1,
				mCornerX1Y0Z0, mCornerX1Y0Z1, mCornerX1Y1Z0, mCornerX1Y1Z1;

			std::unique_ptr<detail::Edge>
				mEdgeXaY0Z0, mEdgeXaY0Z1, mEdgeXaY1Z0, mEdgeXaY1Z1,
				mEdgeYaZ0X0, mEdgeYaZ0X1, mEdgeYaZ1X0, mEdgeYaZ1X1,
				mEdgeZaX0Y0, mEdgeZaX0Y1, mEdgeZaX1Y0, mEdgeZaX1Y1;
			*/

			std::unique_ptr<detail::Face>
				mFaceX0, mFaceX1,
				mFaceY0, mFaceY1,
				mFaceZ0, mFaceZ1;

			boost::signals2::signal<void(std::shared_ptr<Gestures::Grab> grab, bool grabbed)> mPieceGrabChanged;
			boost::signals2::signal<void(bool oldFenceIsTouched, bool newFenceIsTouched)> mFenceIsTouchedChanged;
			size_t mFenceTouchCount;

			boost::signals2::scoped_connection mStyleEffectiveChangedConnection;

			void SetInnerSize(boost::qvm::vec<Geometry::Length, 3> innerSize);
			std::optional<Utils::Geometry::Vec3<bool>> GetCornerInfo(Entity *corner) const;

			template <typename Func>
			boost::signals2::connection AddPieceGrabChangedHandler(Func &&func) { return mPieceGrabChanged.connect(func); }

			bool GetFenceIsBeingTouched();

			template <typename Func>
			boost::signals2::connection AddFenceIsBeingTouchedChangedHandler(Func &&func) { return mFenceIsTouchedChanged.connect(func); }

			void HandleEffectiveStyleChanged(const Styling::Style &oldEffectiveStyle, const Styling::Style &newEffectiveStyle);
			virtual void HandleThemeChanged() override;
			void HandlePieceIsTouchedChanged(bool oldPieceIsTouched, bool newPieceIsTouched);

			void UpdateFence();

			std::unique_ptr<detail::Corner> AddCornerUnowned(boost::qvm::vec<bool, 3> position);
			std::unique_ptr<detail::Edge> AddEdgeUnowned(Styling::Axis axis, boost::qvm::vec<bool, 2> position);
			std::unique_ptr<detail::Face> AddFaceUnowned(Styling::Axis axis, bool position);
	};
}

#endif
