#ifndef Unicorn_Xr_Gestures_Grab_hpp
#define Unicorn_Xr_Gestures_Grab_hpp

#include <boost/qvm/quat.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

#include "Gesture.hpp"
#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Pose.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

namespace Unicorn::Xr::Gestures
{
	class Grab :
		public Gesture
	{
		public:
			std::shared_ptr<Entity> GetTarget() const;
			Geometry::Sphere GetSphere() const;
			boost::qvm::quat<double> GetOrientation() const;

			Pose GetPose() const;

			template <typename Func>
			boost::signals2::connection AddPoseChangedHandler(Func &&func) { return mPoseChanged.connect(func); }
			template <typename Func>
			void RemovePoseChangedHandler(Func &&func) { mPoseChanged.disconnect(func); }
		protected:
			Geometry::Sphere mSphere;
			boost::qvm::quat<double> mOrientation;
			boost::signals2::signal<void (const Geometry::Sphere &, const Geometry::Sphere &)> mSphereChanged;
			boost::signals2::signal<void (const Pose &, const Pose &)> mPoseChanged;
			boost::signals2::signal<void (Geometry::Length, Geometry::Length)> mRadiusChanged;

			Grab(const std::shared_ptr<Viewers::Viewer> &viewer, const Geometry::Sphere &sphere, const boost::qvm::quat<double> &orientation);

			virtual void Propogate(std::shared_ptr<Entity> entity) override;
		private:
			std::shared_ptr<Entity> mGrabbedEntity;

			bool PropogateImpl(std::shared_ptr<Entity> entity);
	};

	class AbsoluteGrab :
		public Grab
	{
		public:
			AbsoluteGrab(const std::shared_ptr<Viewers::Viewer> &viewer, const Geometry::Sphere &sphere, const boost::qvm::quat<double> &orientation);
			AbsoluteGrab(const std::shared_ptr<Viewers::Viewer> &viewer, const Pose &pose, Geometry::Length radius);

			void SetSphere(const Geometry::Sphere &sphere);
			void SetOrientation(const boost::qvm::quat<double> &orientation);
			void SetPose(const Pose &pose);
			void SetRadius(Geometry::Length radius);

			using Gesture::Unmake;
	};
}

#endif
