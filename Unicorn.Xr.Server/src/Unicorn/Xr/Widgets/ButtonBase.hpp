#ifndef Unicorn_Xr_Widgets_ButtonBase_hpp
#define Unicorn_Xr_Widgets_ButtonBase_hpp

#include <memory>
#include <unordered_map>

#include "Unicorn/Xr/detail/Parts/Plane.hpp"
#include "Unicorn/Xr/Layout/Alignment.hpp"

#include "Widget.hpp"
#include "detail/ButtonBlock.hpp"
#include "Containers/FilledContainer.hpp"

namespace Unicorn::Xr::Widgets
{
	class ButtonBase :
		public Widget
	{
		public:
			ButtonBase();

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);

			bool GetIsHighlighted() const;
			void SetIsHighlighted(bool isHighlighted);

			Geometry::Length GetCurrentMaxTravel() const;
			void SetCurrentMaxTravel(Geometry::Length currentMaxTravel);
			Geometry::Length GetMaxMaxTravel() const;
			void SetMaxMaxTravel(Geometry::Length maxMaxTravel);

			template <typename Func>
			boost::signals2::connection AddTravelRatioChangedHandler(Func &&func) { return mTravelRatioChanged.connect(func); }

			template <typename Func>
			boost::signals2::connection AddPressedHandler(Func &&func) { return mPressed.connect(func); }

			template <typename Func>
			boost::signals2::connection AddReleasedHandler(Func &&func) { return mReleased.connect(func); }
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleTravelRatioChanged(double oldTravelRatio, double newTravelRatio);
			virtual void HandlePressed();
			virtual void HandleReleased();
		private:
			bool mIsPressed;

			boost::signals2::signal<void (double oldTravelRatio, double newTravelRatio)> mTravelRatioChanged;
			boost::signals2::signal<void ()> mPressed;
			boost::signals2::signal<void ()> mReleased;

			Geometry::Length mCurrentMaxTravel;
			Geometry::Length mMaxMaxTravel;

			std::unique_ptr<detail::ButtonBlock> mBlock;
			std::unique_ptr<Xr::detail::Parts::Plane> mPlaneTop;
			std::unique_ptr<Xr::detail::Parts::Plane> mPlaneLeft;
			std::unique_ptr<Xr::detail::Parts::Plane> mPlaneRight;
			std::unique_ptr<Xr::detail::Parts::Plane> mPlaneBottom;
			std::unique_ptr<Xr::detail::Parts::Plane> mPlaneBack;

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
