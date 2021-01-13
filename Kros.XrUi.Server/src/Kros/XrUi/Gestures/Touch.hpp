#ifndef Unicorn_Xr_Gestures_Touch_hpp
#define Unicorn_Xr_Gestures_Touch_hpp

#include "Gesture.hpp"
#include "Unicorn/Xr/Geometry/Space.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

namespace Unicorn::Xr::Gestures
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
			std::unordered_map<Entity*, boost::signals2::scoped_connection> mPropagatedEntities;

			virtual void InjectInto(Root *root) override;

			bool Propagate(Entity *entity);
			void Unpropagate(Entity *entity);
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

namespace Unicorn::Xr::Gestures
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
