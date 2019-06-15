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

			Pointing(Viewer *viewer);
			Pointing(Viewer *viewer, const Geometry::Ray &ray);
		private:
			std::unordered_map<Entity*, boost::signals2::scoped_connection> mPropagatedEntities;

			virtual void InjectInto(Root *root) override;

			bool Propagate(Entity *entity);
			bool PropagateImpl(Entity *entity);
			void Unpropagate(Entity *entity);
	};

	class AbsolutePointing :
		public Pointing
	{
		public:
			AbsolutePointing(Viewer *viewer);
			AbsolutePointing(Viewer *viewer, const Geometry::Ray &ray);

			using Gesture::Unmake;

			void SetRay(const Geometry::Ray &ray);
	};
}

#endif
