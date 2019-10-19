#ifndef Unicorn_Xr_Widgets_detail_SliderHandle_hpp
#define Unicorn_Xr_Widgets_detail_SliderHandle_hpp

#include <Unicorn/Utils/Poly/poly_any.hpp>

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Gestures/Grab.hpp"
#include "Unicorn/Xr/Styling/Axis.hpp"
#include "Unicorn/Xr/Styling/Material.hpp"
#include "Unicorn/Xr/Widgets/Features/Feature.hpp"

namespace Unicorn::Xr::Widgets
{
	class SliderBase;

	namespace Features
	{
		class ScalarSlider;
	}

	namespace detail
	{
		class SliderHandle :
			public Widget // TODO: inherit Feature<double>
		{
			friend class Widgets::SliderBase;
			friend Features::ScalarSlider;

			public:
				SliderHandle
				(
					std::shared_ptr<Sources::Source<std::pair<double, double>>> boundsSource
				);

				virtual bool GetGrabTargetable() const override;

				bool GetIsGrabbed() const;

				bool GetIsEnabled() const;
				void SetIsEnabled(bool isEnabled);
			protected:
				// TODO: Event for PhysicalOrientation changing.
				Styling::Axis GetAxis() const;
				void SetAxis(Styling::Axis Axis);

				// Primary aligned (not directed)
				void SetMinPa(Geometry::Length minPa);
				void SetMaxPa(Geometry::Length maxPa);
				
				void SetMaterials(const Styling::Material &materialBase, const Styling::Material &materialHighlighted);
			private:
				boost::signals2::signal<void ()> mGrabDetached;

				std::unique_ptr<Xr::detail::Parts::Cube> mCube;
				
				// TODO: Optional or have poly_any be nullable?
				std::optional<Utils::poly_any<Styling::Material>> mMaterialBase;
				std::optional<Utils::poly_any<Styling::Material>> mMaterialHighlighted;
				
				bool mIsHighlighted;
				
				bool mIsEnabled;
				Styling::Axis mAxis;
				Geometry::Length mMinPa;
				Geometry::Length mMaxPa;

				std::shared_ptr<Gestures::RelativeGrab> mGrab;
				boost::signals2::connection mGrabUnmadeConnection;
				boost::signals2::connection mGrabMoveConnection;
				Geometry::Length mGrabMoveExcess;

				Sources::WrapperSource<std::pair<double, double>> mBoundsSource;

				double GetMinimumNocrash() const;
				double GetMaximumNocrash() const;

				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;

				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
				void AttachGrab(const std::shared_ptr<Gestures::Grab> &grab);
				void DetachGrab();
				void OnGrabMoved(const Pose &oldPose, const Pose &newPose);

				virtual void UpdateParts() = 0;
		};
	}
}

#endif
