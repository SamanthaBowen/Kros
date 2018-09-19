#ifndef Unicorn_Xr_Gestures_Pointing_hpp
#define Unicorn_Xr_Gestures_Pointing_hpp

#include <boost/signals2/signal.hpp>

#include "Gesture.hpp"
#include "Unicorn/Xr/Geometry/Ray.hpp"

namespace Unicorn::Xr::Gestures
{
	class Pointing :
		public Gesture
	{
		public:
			Geometry::Ray GetRay() const;
		protected:
			Geometry::Ray mRay;

			Pointing(const std::shared_ptr<Viewer> &viewer);
			Pointing(const std::shared_ptr<Viewer> &viewer, const Geometry::Ray &ray);
		private:
			std::unordered_set<std::shared_ptr<Entity>> mPropagatedEntities;

			virtual void InjectInto(std::shared_ptr<Entity> entity) override;

			bool Propagate(std::shared_ptr<Entity> entity);
			bool PropagateImpl(std::shared_ptr<Entity> entity);
			void Unpropagate(std::shared_ptr<Entity> entity);
	};

	class AbsolutePointing :
		public Pointing
	{
		public:
			AbsolutePointing(const std::shared_ptr<Viewer> &viewer);
			AbsolutePointing(const std::shared_ptr<Viewer> &viewer, const Geometry::Ray &ray);

			void SetRay(const Geometry::Ray &ray);
	};
}

#endif
