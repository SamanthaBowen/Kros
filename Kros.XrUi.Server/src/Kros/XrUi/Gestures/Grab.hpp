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

#ifndef Kros_XrUi_Gestures_Grab_hpp
#define Kros_XrUi_Gestures_Grab_hpp

#include <boost/qvm/quat.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

#include "Gesture.hpp"
#include "GrabInfo.hpp"
#include "Kros/XrUi/Entity.hpp"
#include "Kros/XrUi/Pose.hpp"
#include "Kros/XrUi/Geometry/Sphere.hpp"

namespace Kros::XrUi::Gestures
{
	class RelativeGrab;

	//! \brief Represents a grab gesture.
	class Grab :
		public Gesture
	{
		friend RelativeGrab;

		public:
			Entity *GetTarget() const;
			std::optional<GrabInfo> GetInfoRelativeTo(Geometry::Space space) const;

			//! \brief Get the sphere of the grab info relative to the given Space.
			std::optional<Geometry::Sphere> GetSphereRelativeTo(Geometry::Space space) const;

			//! \brief Get the pose of the grab info relative to the given Space.
			std::optional<Pose> GetPoseRelativeTo(Geometry::Space space) const;

			//! \param handler A function object of signiture `void (const std::optional<GrabInfo>& oldValue, const std::optional<GrabInfo>& newValue)`.
			template <typename Handler>
			boost::signals2::connection AddInfoChangedHandler(const Geometry::Space &base, Handler &&handler);

			//! \param handler A function object of signiture `void (const std::optional<Pose>& oldValue, const std::optional<Pose>& newValue)`.
			template <typename Handler>
			boost::signals2::connection AddPoseChangedHandler(const Geometry::Space &base, Handler &&handler);
		protected:
			Geometry::Space mSpace;
			GrabInfo mInfo;

			boost::signals2::signal<void (const GrabInfo &, const GrabInfo &)> mInfoChanged;

			Grab(Viewer *viewer, Geometry::Space space);
			Grab(Viewer *viewer, Geometry::Space space, const Geometry::Sphere &sphere, const boost::qvm::quat<double> &orientation);
		private:
			Entity *mTarget;
			boost::signals2::scoped_connection mTargetDestroyedConnection;

			virtual void InjectInto(Root *root) override;
			bool TryEnter(Entity *entity);
			bool TryEnter(Entity *entity, Pose entityPoseRelativeToSpace);
	};

	class AbsoluteGrab :
		public Grab
	{
		public:
			AbsoluteGrab(Viewer *viewer, Geometry::Space space);
			AbsoluteGrab(Viewer *viewer, Geometry::Space space, const Geometry::Sphere &sphere, const boost::qvm::quat<double> &orientation);
			AbsoluteGrab(Viewer *viewer, Geometry::Space space, const Pose &pose, Geometry::Length radius);
			AbsoluteGrab(Viewer *viewer, Geometry::Space space, Geometry::Length radius);

			using Gesture::Unmake;

			void SetInfo(const GrabInfo &info);
			void SetSphere(const Geometry::Sphere &sphere);
			void SetOrientation(const boost::qvm::quat<double> &orientation);
			void SetPose(const Pose &pose);
			void SetRadius(Geometry::Length radius);
	};
}

#include "RelativeGrab.hpp"

namespace Kros::XrUi::Gestures
{
	template <typename Handler>
	boost::signals2::connection Grab::AddInfoChangedHandler
	(
		const Geometry::Space &base, Handler &&handler
	)
	{
		return
			std::make_shared<Gestures::RelativeGrab>
			(
				std::static_pointer_cast<Grab>(shared_from_this()),
				base
			)
				->AddInfoChangedHandler(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection Grab::AddPoseChangedHandler(const Geometry::Space &base, Handler &&handler)
	{
		return
			AddInfoChangedHandler
			(
				base,
				[handler { std::forward<Handler>(handler) }]
				(const auto &oi, const auto &ni)
				{
					std::optional<Pose> op;
					std::optional<Pose> np;

					if (oi)
						op = oi->GetPose();
					if (ni)
						np = ni->GetPose();

					if (op != np)
						handler(op, np);
				}
			);
	}
}

#endif
