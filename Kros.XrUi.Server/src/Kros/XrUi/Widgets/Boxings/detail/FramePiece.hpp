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

#ifndef Kros_XrUi_Widgets_Boxings_detail_FramePiece_hpp
#define Kros_XrUi_Widgets_Boxings_detail_FramePiece_hpp

#include "Kros/XrUi/UiElement.hpp"

namespace Kros::XrUi::Widgets
{
	class BoxingFrame;
}

namespace Kros::XrUi::Widgets::detail
{
	class FramePiece :
		public UiElement
	{
		friend BoxingFrame;

		public:
			enum class Mode
			{
				Invisible,
				Wisp,
				Solid
			};

			FramePiece(Utils::Text::utf8 name);

			virtual Mode GetMode() const = 0;
			virtual void SetMode(Mode mode) = 0;

			template <typename Func>
			boost::signals2::connection AddIsBeingTouchedChangedHandler(Func &&func) { return mIsTouchedChanged.connect(func); }

			template <typename Func>
			boost::signals2::connection AddGrabChangedHandler(Func &&func) { return mGrabChanged.connect(func); }
		protected:
			virtual void HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched) override;
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;
		private:
			boost::signals2::signal<void(bool oldIsTouched, bool newIsTouched)> mIsTouchedChanged;
			boost::signals2::signal<void(std::shared_ptr<Gestures::Grab>, bool grabbed)> mGrabChanged;

			virtual bool GetTouchTargetableImpl() const override;
			virtual bool GetGrabTargetableImpl() const override;
	};
}

#endif
