#ifndef Unicorn_Xr_Gestures_Pointing_hpp
#define Unicorn_Xr_Gestures_Pointing_hpp

#include <boost/signals2/signal.hpp>

#include "../Geometry/Ray.hpp"
#include "../Entity.hpp"

#include "Gesture.hpp"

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

			Pointing();
			Pointing(const Geometry::Ray &ray);

			virtual void Propogate(std::shared_ptr<Entity> entity) override;
		private:
			bool PropogateImpl(std::shared_ptr<Entity> entity);
			void UntargetAll(std::shared_ptr<Entity> entity);
	};

	class AbsolutePointing :
		public Pointing
	{
		public:
			AbsolutePointing();
			AbsolutePointing(const Geometry::Ray &ray);

			void SetRay(const Geometry::Ray &ray);
	};
}
}
}

#endif
