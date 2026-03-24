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

#ifndef Kros_XrUi_Widgets_TestWidget_hpp
#define Kros_XrUi_Widgets_TestWidget_hpp

#include <memory>

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Widget.hpp"

namespace Kros::XrUi::Widgets
{
	class TestWidget :
		public Widget
	{
		public:
			TestWidget();
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;
			bool mIsHighlighted;

			virtual bool GetPointingTargetableImpl() const override;
			virtual bool GetGrabTargetableImpl() const override;
			virtual void HandlePointingStarted() override;
			virtual void HandlePointingEnded() override;
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;

			void UpdateMaterial();
	};
}

#endif
