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

#ifndef Kros_XrUi_Widgets_ButtonBase_hpp
#define Kros_XrUi_Widgets_ButtonBase_hpp

#include <memory>
#include <unordered_map>

#include "Kros/XrUi/detail/Parts/Plane.hpp"
#include "Kros/XrUi/Layout/Alignment.hpp"
#include "Kros/XrUi/Styling/StylePseudoTag.hpp"

#include "Widget.hpp"
#include "detail/ButtonBlock.hpp"
#include "Containers/FilledContainer.hpp"

namespace Kros::XrUi::Widgets
{
	class ButtonBase :
		public Widget
	{
		public:
			ButtonBase();
			ButtonBase(std::shared_ptr<Widget> faceWidget);
			ButtonBase(std::unique_ptr<Widget> faceWidget);

			//! \brief Get the Widget that is affixed to the front face of the button.
			Widget *GetFaceWidget() const;

			/*!
				\brief Set the Widget that is affixed to the front face of the button.

				This allows the programmer to add text and picture labels to the button.
			*/
			void SetFaceWidget(Widget *faceWidget);
			
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);
			void SetFaceWidget(std::unique_ptr<Widget> faceWidget);

			template <typename Func>
			boost::signals2::connection AddTraveledRatioChangedHandler(Func &&func) { return mTraveledRatioChanged.connect(func); }

			template <typename Func>
			boost::signals2::connection AddPressedHandler(Func &&func) { return mPressed.connect(func); }

			template <typename Func>
			boost::signals2::connection AddReleasedHandler(Func &&func) { return mReleased.connect(func); }
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleTraveledRatioChanged(double oldTraveledRatio, double newTraveledRatio);
			virtual void HandlePressed();
			virtual void HandleReleased();
		private:
			bool mIsPressed;

			boost::signals2::signal<void (double oldTraveledRatio, double newTraveledRatio)> mTraveledRatioChanged;
			boost::signals2::signal<void ()> mPressed;
			boost::signals2::signal<void ()> mReleased;

			std::unique_ptr<detail::ButtonBlock> mBlock;
			std::unique_ptr<XrUi::detail::Parts::Plane> mPlaneTop;
			std::unique_ptr<XrUi::detail::Parts::Plane> mPlaneLeft;
			std::unique_ptr<XrUi::detail::Parts::Plane> mPlaneRight;
			std::unique_ptr<XrUi::detail::Parts::Plane> mPlaneBottom;
			std::unique_ptr<XrUi::detail::Parts::Plane> mPlaneBack;

			std::unique_ptr<Containers::FilledContainer> mFaceWidgetContainer;
			Widget *mFaceWidget;

			boost::signals2::scoped_connection mBlockPoseChangedConnection;
			boost::signals2::scoped_connection mFaceWidgetSizeConstraintsChangedConnection;
			boost::signals2::scoped_connection mFaceWidgetSizeChangedConnection;

			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleThemeChanged() override;
			void HandleBlockPoseChanged(const Pose &oldPose, const Pose &newPose);
			void UpdateFaceWidgetPose();
			void UpdateFaceWidgetSize();
			void UpdateParts(bool cancelPush);
			void UpdateSizeConstraints();
	};

	inline Widget *ButtonBase::GetFaceWidget() const
	{
		return mFaceWidget;
	}
}

#endif
