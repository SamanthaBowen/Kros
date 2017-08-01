#ifndef Unicorn_Xr_Widgets_ButtonBase_hpp
#define Unicorn_Xr_Widgets_ButtonBase_hpp

#include <memory>
#include <unordered_map>

#include "../Flow/ContentAlignment.hpp"

#include "Widget.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Parts
	{
		class Plane;
	}

	namespace Widgets
	{
		namespace detail
		{
			class ButtonBlock;
		}

		class ButtonBase :
			public Widget
		{
			public:
				ButtonBase();

				Flow::ContentLinearPosition GetZAlignment() const;
				void SetZAlignment(Flow::ContentLinearPosition zAlignment);

				bool GetIsAutoSizedArea() const;
				void SetIsAutoSizedArea(bool autoSizedArea);
				bool GetIsAutoSizedDepth() const;
				void SetIsAutoSizedDepth(bool autoSizedDepth);

				const std::shared_ptr<Widget> &GetFaceWidget() const;
				void SetFaceWidget(const std::shared_ptr<Widget> &faceWidget);

				bool GetIsHighlighted() const;
				void SetIsHighlighted(bool isHighlighted);

				double GetMaxTravel() const;
				void SetMaxTravel(double maxTravel);

				template <typename Func>
				boost::signals2::connection AddTravelRatioChangedHandler(Func &&func) { return mTravelRatioChanged.connect(func); }

				template <typename Func>
				boost::signals2::connection AddPressedHandler(Func &&func) { return mPressed.connect(func); }

				template <typename Func>
				boost::signals2::connection AddReleasedHandler(Func &&func) { return mReleased.connect(func); }
			protected:
				virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
				virtual void HandleTravelRatioChanged(double oldTravelRatio, double newTravelRatio);
				virtual void HandlePressed();
				virtual void HandleReleased();
			private:
				bool mIsPressed;

				boost::signals2::signal<void (double oldTravelRatio, double newTravelRatio)> mTravelRatioChanged;
				boost::signals2::signal<void ()> mPressed;
				boost::signals2::signal<void ()> mReleased;

				Flow::ContentLinearPosition mZAlignment;
				bool mIsAutoSizedArea;
				bool mIsAutoSizedDepth;

				double mMaxTravel;

				std::shared_ptr<detail::ButtonBlock> mBlock;
				std::shared_ptr<Xr::Parts::Plane> mPlaneTop;
				std::shared_ptr<Xr::Parts::Plane> mPlaneLeft;
				std::shared_ptr<Xr::Parts::Plane> mPlaneRight;
				std::shared_ptr<Xr::Parts::Plane> mPlaneBottom;
				std::shared_ptr<Xr::Parts::Plane> mPlaneBack;

				std::shared_ptr<Widget> mFaceWidget;

				boost::signals2::scoped_connection mBlockPoseChangedConnection;
				boost::signals2::scoped_connection mFaceWidgetSizeChangedConnection;

				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				virtual void HandleThemeChanged() override;
				void HandleBlockPoseChanged(const Pose &oldPose, const Pose &newPose);
				void UpdateFaceWidget();
				void UpdateFaceWidgetPose();
				void UpdateParts(bool cancelPush);
				void UpdatePreferredSize();
				void UpdateAutoSizing();
		};

		inline const std::shared_ptr<Widget> &ButtonBase::GetFaceWidget() const
		{
			return mFaceWidget;
		}
	}
}
}

#endif
