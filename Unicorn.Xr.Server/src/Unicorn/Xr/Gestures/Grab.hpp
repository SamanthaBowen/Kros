#ifndef Unicorn_Xr_Gestures_Grab_hpp
#define Unicorn_Xr_Gestures_Grab_hpp

#include <boost/qvm/quat.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

#include "Gesture.hpp"
#include "GrabInfo.hpp"
#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Pose.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

namespace Unicorn::Xr::Gestures
{
	class RelativeGrab;

	class Grab :
		public Gesture
	{
		friend RelativeGrab;

		public:
			Entity *GetTarget() const;
			std::optional<GrabInfo> GetInfoRelativeTo(Geometry::Space space) const;
			std::optional<Geometry::Sphere> GetSphereRelativeTo(Geometry::Space space) const;

			template <typename Func>
			boost::signals2::connection AddInfoChangedHandler(const Geometry::Space &base, Func &&func);
		protected:
			Geometry::Space mSpace;
			GrabInfo mInfo;

			boost::signals2::signal<void (const GrabInfo &, const GrabInfo &)> mInfoChanged;

			Grab(Viewer *viewer, Geometry::Space space);
			Grab(Viewer *viewer, Geometry::Space space, const Geometry::Sphere &sphere, const boost::qvm::quat<double> &orientation);
		private:
			Entity *mGrabbedEntity;
			boost::signals2::scoped_connection mGrabbedEntityDestroyedConnection;

			virtual void InjectInto(Root *root) override;
			bool PropagateImpl(Entity *entity);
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

#endif
