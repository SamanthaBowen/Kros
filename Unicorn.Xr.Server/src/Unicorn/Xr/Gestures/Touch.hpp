#ifndef Unicorn_Xr_Gestures_Touch_hpp
#define Unicorn_Xr_Gestures_Touch_hpp

#include "Gesture.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Gestures
{
	class Touch :
		public Gesture
	{
		public:
			Geometry::Sphere GetSphere() const;
		protected:
			Geometry::Sphere mSphere;

			Touch(const std::shared_ptr<Viewers::Viewer> &viewer);
			Touch(const std::shared_ptr<Viewers::Viewer> &viewer, const Geometry::Sphere &sphere);

			virtual void Propogate(std::shared_ptr<Entity> entity) override;
		private:
			bool PropogateImpl(std::shared_ptr<Entity> entity);
			void UntargetAll(std::shared_ptr<Entity> entity);
	};

	class AbsoluteTouch :
		public Touch
	{
		public:
			AbsoluteTouch(const std::shared_ptr<Viewers::Viewer> &viewer);
			AbsoluteTouch(const std::shared_ptr<Viewers::Viewer> &viewer, const Geometry::Sphere &sphere);

			void SetSphere(const Geometry::Sphere &sphere);
	};
}
}
}

#endif
