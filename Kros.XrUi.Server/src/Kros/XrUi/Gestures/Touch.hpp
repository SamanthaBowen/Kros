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

#ifndef Kros_XrUi_Gestures_Touch_hpp
#define Kros_XrUi_Gestures_Touch_hpp

#include "Gesture.hpp"
#include "Kros/XrUi/Geometry/Space.hpp"
#include "Kros/XrUi/Geometry/Sphere.hpp"

namespace Kros::XrUi::Gestures
{
	namespace detail
	{
		class RelativeTouch;
	}

	// TODO: Have Pointing, Touch, Push, and maybe others inherit from PropagatingGesture.
	//! \brief Represents a touch gesture.
	class Touch :
		public Gesture
	{
		friend detail::RelativeTouch;

		public:
			std::optional<Geometry::Sphere> GetSphereRelativeTo(Geometry::Space space) const;

			//! \param handler A function object with signiture `void (const std::optional<Sphere>& oldValue, const std::optional<Sphere>& newValue)`.
			template <typename Handler>
			boost::signals2::connection AddSphereChangedHandler(const Geometry::Space &base, Handler &&handler);
		protected:
			Geometry::Space mSpace;
			Geometry::Sphere mSphere;

			boost::signals2::signal
			<
				void (const Geometry::Sphere &oldSphere, const Geometry::Sphere &newSphere)
			>
			mSphereChanged;

			Touch(Viewer *viewer, Geometry::Space space);
			Touch(Viewer *viewer, Geometry::Space space, const Geometry::Sphere &sphere);
		private:
			std::unordered_map<Entity*, boost::signals2::scoped_connection> mEnteredEntities;

			virtual void InjectInto(Root *root) override;

			bool TryEnter(Entity *entity);
			bool TryEnter(Entity *entity, Pose entityPoseRelativeToSpace);
			void Exit(Entity *entity);
	};

	class AbsoluteTouch :
		public Touch
	{
		public:
			AbsoluteTouch(Viewer *viewer, Geometry::Space space);
			AbsoluteTouch(Viewer *viewer, Geometry::Space space, const Geometry::Sphere &sphere);

			using Gesture::Unmake;

			void SetSphere(const Geometry::Sphere &sphere);
	};
}

#include "detail/RelativeTouch.hpp"

namespace Kros::XrUi::Gestures
{
	template <typename Handler>
	boost::signals2::connection Touch::AddSphereChangedHandler
	(
		const Geometry::Space &base, Handler &&handler
	)
	{
		return
			std::make_shared<Gestures::detail::RelativeTouch>
			(
				std::static_pointer_cast<Touch>(shared_from_this()),
				base
			)
				->AddSphereChangedHandler(std::forward<Handler>(handler));
	}
}

#endif
