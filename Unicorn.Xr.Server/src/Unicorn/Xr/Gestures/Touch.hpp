#ifndef Unicorn_Xr_Gestures_Touch_hpp
#define Unicorn_Xr_Gestures_Touch_hpp

#include "Gesture.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

namespace Unicorn::Xr::Gestures
{
	// TODO: Have Pointing, Touch, Push, and maybe others inherit from PropagatingGesture.
	class Touch :
		public Gesture
	{
		public:
			Geometry::Sphere GetSphere() const;
		protected:
			Geometry::Sphere mSphere;

			Touch(Viewer *viewer);
			Touch(Viewer *viewer, const Geometry::Sphere &sphere);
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
			AbsoluteTouch(Viewer *viewer);
			AbsoluteTouch(Viewer *viewer, const Geometry::Sphere &sphere);

			using Gesture::Unmake;

			void SetSphere(const Geometry::Sphere &sphere);
	};
}

#endif
