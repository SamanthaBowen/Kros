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

#ifndef Kros_XrUi_Widgets_detail_SliderControl_hpp
#define Kros_XrUi_Widgets_detail_SliderControl_hpp

#include <Kros/Utils/Poly/poly_any.hpp>

#include "Kros/XrUi/SimpleUiElement.hpp"
#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/Gestures/Grab.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Styling/Axis.hpp"
#include "Kros/XrUi/Styling/StylePseudoTag.hpp"
#include "Kros/XrUi/Widgets/Features/Feature.hpp"

namespace Kros::XrUi::Widgets
{
	class SliderBase;

	namespace Features
	{
		class ScalarSlider;
	}

	namespace detail
	{
		class SliderControl :
			public SimpleUiElement
		{
			friend Widgets::SliderBase;
			friend Features::ScalarSlider;

			public:
				SliderControl
				(
					std::shared_ptr<Sources::Source<std::pair<double, double>>> boundsSource
				);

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
				
				void SetMaterial(const Scenes::Material &material);
			private:
				boost::signals2::signal<void ()> mGrabDetached;

				std::unique_ptr<XrUi::detail::Parts::Cube> mCube;
				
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

				virtual bool GetGrabTargetableImpl() const override;

				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
				void AttachGrab(const std::shared_ptr<Gestures::Grab> &grab);
				void DetachGrab();
				void OnGrabMoved(const std::optional<Pose> &oldPose, const std::optional<Pose> &newPose);

				virtual void UpdateParts() = 0;
		};
	}
}

#endif
