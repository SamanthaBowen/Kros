#ifndef Unicorn_Xr_Gestures_Grab_hpp
#define Unicorn_Xr_Gestures_Grab_hpp

#include <boost/qvm/quat.hpp>
#include <boost/qvm/vec.hpp>

#include "../Pose.hpp"
#include "../Geometry/Sphere.hpp"
#include "Gesture.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Gestures
{
	class Grab :
		public Gesture
	{
		public:
			std::shared_ptr<Entity> GetTarget() const;
			Geometry::Sphere GetSphere() const;
			boost::qvm::quat<double> GetOrientation() const;
			Pose GetPose() const;
		protected:
			Geometry::Sphere mSphere;
			boost::qvm::quat<double> mOrientation;

			Grab(const Geometry::Sphere &sphere, const boost::qvm::quat<double> &orientation);

			virtual void Propogate(std::shared_ptr<Entity> entity) override;
		private:
			std::shared_ptr<Entity> mGrabbedEntity;

			bool PropogateImpl(std::shared_ptr<Entity> entity);
	};

	class AbsoluteGrab :
		public Grab
	{
		public:
			AbsoluteGrab(const Geometry::Sphere &sphere, const boost::qvm::quat<double> &orientation);

			void SetSphere(const Geometry::Sphere &sphere);
			void SetOrientation(const boost::qvm::quat<double> &orientation);
			void SetPose(const Pose &pose);

			using Gesture::Unmake;
	};
}
}
}

#endif
