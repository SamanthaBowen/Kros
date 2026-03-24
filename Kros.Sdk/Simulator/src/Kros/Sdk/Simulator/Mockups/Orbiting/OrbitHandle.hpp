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

#ifndef Kros_Sdk_Simulator_Mockups_Orbiting_OrbitHandle_hpp
#define Kros_Sdk_Simulator_Mockups_Orbiting_OrbitHandle_hpp

#include <vector>

#include <Kros/XrUi/Widgets/Widget.hpp>

namespace Kros::XrUi::detail::Parts
{
	class Cube;
	class IsoscelesTriangularPrism;
}

namespace Kros::Sdk::Simulator::Mockups::Orbiting
{
	class Orbit;
	class OrbitTrack;
	class OrbitMount;

	//! \brief Widget for moving the Orbit's mounted Entity around.
	class OrbitHandle :
		public XrUi::Widgets::Widget
	{
		friend Orbit;
		friend OrbitMount;

		public:
			OrbitHandle
			(
				Orbit *orbit,
				XrUi::Geometry::Length minimumRadius, XrUi::Geometry::Length maximumRadius,
				XrUi::Geometry::Length radius, XrUi::Geometry::Length arcLength,
				size_t segmentCount
			);
			virtual ~OrbitHandle();

			XrUi::Geometry::Length GetThickness() const;
			XrUi::Geometry::Length GetDepth() const;
			void SetRadius(XrUi::Geometry::Length radius);
		private:
			Orbit *mOrbit;

			XrUi::Geometry::Length mRadiusMin;
			XrUi::Geometry::Length mRadiusMax;
			XrUi::Geometry::Length mRadius;
			XrUi::Geometry::Length mArcLength;

			std::unique_ptr<XrUi::detail::Parts::IsoscelesTriangularPrism> mSegmentEndLeft;
			std::unique_ptr<XrUi::detail::Parts::IsoscelesTriangularPrism> mSegmentEndRight;
			std::unique_ptr<XrUi::detail::Parts::IsoscelesTriangularPrism> mSegmentEndBottom;
			std::unique_ptr<XrUi::detail::Parts::IsoscelesTriangularPrism> mSegmentEndTop;
			std::vector<std::unique_ptr<XrUi::detail::Parts::Cube>> mSegmentsXZ;
			std::vector<std::unique_ptr<XrUi::detail::Parts::Cube>> mSegmentsYZ;

			std::unique_ptr<OrbitMount> mMount;

			boost::signals2::scoped_connection mGrabMovedConnection;
			boost::qvm::quat<double> mGrabInitialOrientation;
			std::optional<boost::qvm::quat<double>> mGrabInitialGrabOrientation;

			virtual bool GetGrabTargetableImpl() const override final;
			virtual void HandleEffectiveStyleChanged(const XrUi::Styling::Style &oldStyle, const XrUi::Styling::Style &newStyle) override final;
			virtual void HandleGrabStarted(const std::shared_ptr<XrUi::Gestures::Grab> &grab) override final;
			virtual void HandleGrabEnded(const std::shared_ptr<XrUi::Gestures::Grab> &grab) override final;
			void HandleGrabMoved(const std::shared_ptr<XrUi::Gestures::Grab> &grab, const std::optional<XrUi::Pose> &newPose);

			void UpdateOrientation();
			bool GetIntersectsTrack(OrbitTrack *track);
			void SnapToTrack(OrbitTrack *track);
	};
}

#endif
