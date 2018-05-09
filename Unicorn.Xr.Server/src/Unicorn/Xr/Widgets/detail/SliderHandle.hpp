#ifndef Unicorn_Xr_Widgets_detail_SliderHandle_hpp
#define Unicorn_Xr_Widgets_detail_SliderHandle_hpp

#include "Unicorn/Xr/Flow/ContentOrientation.hpp"
#include "Unicorn/Xr/Gestures/Grab.hpp"
#include "Unicorn/Xr/Parts/Cube.hpp"
#include "Unicorn/Xr/Widgets/Features/Feature.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class SliderBase;

	namespace Features
	{
		class SliderBar;
	}

	namespace detail
	{
		class SliderHandle :
			public Widget // TODO: inherit Feature<double>
		{
			friend class Widgets::SliderBase;
			friend Features::SliderBar;

			public:
				SliderHandle();

				virtual bool GetGrabTargetable() const override;

				bool GetIsGrabbed() const;

				bool GetIsEnabled() const;
				void SetIsEnabled(bool isEnabled);

				Flow::ContentOrientation GetFlowOrientation() const;
				void SetFlowOrientation(Flow::ContentOrientation orientation);

				// Primary aligned (not directed)
				void SetMinPa(double minPa);
				void SetMaxPa(double maxPa);
			private:
				boost::signals2::signal<void ()> mGrabDetached;

				Sources::WrapperSource<double> mWrapperSource;

				bool mIsEnabled;
				Flow::ContentOrientation mOrientation;
				double mMinPa;
				double mMaxPa;
				std::shared_ptr<Parts::Cube> mCube;

				std::shared_ptr<Gestures::RelativeGrab> mGrab;
				boost::signals2::connection mGrabUnmadeConnection;
				boost::signals2::connection mGrabMoveConnection;
				double mGrabMoveExcess;

				// Primary aligned (not directed)
				template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
				E Pa(const V &vec) const;

				template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
				E &Pa(V &vec) const;

				double GetValue();
				double GetValueNocrash();
				void SetValue(double value);

				virtual void HandleThemeChanged() override;
				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;

				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
				void AttachGrab(const std::shared_ptr<Gestures::Grab> &grab);
				void DetachGrab();
				void OnGrabMoved(const Pose &oldPose, const Pose &newPose);

				void UpdateParts();
		};

		template <typename V, typename E>
		E SliderHandle::Pa(const V &vec) const
		{
			switch (mOrientation)
			{
				case Flow::ContentOrientation::Horizontal:
				case Flow::ContentOrientation::Auto:
					return boost::qvm::X(vec);
				case Flow::ContentOrientation::Vertical:
					return boost::qvm::Y(vec);
			}
		}

		template <typename V, typename E>
		E &SliderHandle::Pa(V &vec) const
		{
			switch (mOrientation)
			{
				case Flow::ContentOrientation::Horizontal:
				case Flow::ContentOrientation::Auto:
					return boost::qvm::X(vec);
				case Flow::ContentOrientation::Vertical:
					return boost::qvm::Y(vec);
			}
		}
	}
}
}
}

#endif
