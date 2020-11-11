#ifndef Unicorn_Xr_Gestures_Pointing_hpp
#define Unicorn_Xr_Gestures_Pointing_hpp

#include <boost/signals2/signal.hpp>
#include <Unicorn/Utils/Geometry/Ray.hpp>

#include "Gesture.hpp"

namespace Unicorn::Xr::Gestures
{
	/*!
		\brief Represents a pointing gesture.
	*/
	class Pointing :
		public Gesture
	{
		public:
			std::optional<Utils::Geometry::Ray> GetRayRelativeTo(Geometry::Space space) const;
		protected:
			Geometry::Space mSpace;
			Utils::Geometry::Ray mRay;

			Pointing(Viewer *viewer, Geometry::Space space);
			Pointing(Viewer *viewer, Geometry::Space space, const Utils::Geometry::Ray &ray);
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
			AbsolutePointing(Viewer *viewer, Geometry::Space space);
			AbsolutePointing(Viewer *viewer, Geometry::Space space, const Utils::Geometry::Ray &ray);

			using Gesture::Unmake;

			void SetRay(const Utils::Geometry::Ray &ray);
	};
}

#endif
