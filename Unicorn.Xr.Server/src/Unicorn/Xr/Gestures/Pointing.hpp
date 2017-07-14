#ifndef Unicorn_Xr_Gestures_Pointing_hpp
#define Unicorn_Xr_Gestures_Pointing_hpp

#include <boost/signals2/signal.hpp>

#include "Gesture.hpp"
#include "Unicorn/Xr/Geometry/Ray.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Gestures
{
	class Pointing :
		public Gesture
	{
		public:
			Geometry::Ray GetRay() const;
		protected:
			Geometry::Ray mRay;

			Pointing(const std::shared_ptr<Viewers::Viewer> &viewer);
			Pointing(const std::shared_ptr<Viewers::Viewer> &viewer, const Geometry::Ray &ray);

			virtual void Propogate(std::shared_ptr<Entity> entity) override;
		private:
			bool PropogateImpl(std::shared_ptr<Entity> entity);
			void UntargetAll(std::shared_ptr<Entity> entity);
	};

	class AbsolutePointing :
		public Pointing
	{
		public:
			AbsolutePointing(const std::shared_ptr<Viewers::Viewer> &viewer);
			AbsolutePointing(const std::shared_ptr<Viewers::Viewer> &viewer, const Geometry::Ray &ray);

			void SetRay(const Geometry::Ray &ray);
	};
}
}
}

#endif
