#ifndef Kros_XrUi_Gestures_Pointing_hpp
#define Kros_XrUi_Gestures_Pointing_hpp

#include <boost/signals2/signal.hpp>
#include <Kros/Utils/Geometry/Ray.hpp>

#include "Gesture.hpp"

namespace Kros::XrUi::Gestures
{
	//! \brief Represents a pointing gesture.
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
			std::unordered_map<Entity*, boost::signals2::scoped_connection> mEnteredEntities;

			virtual void InjectInto(Root *root) override;

			bool TryEnter(Entity *entity);
			bool TryEnter(Entity *entity, bool contacts);
			void Exit(Entity *entity);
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
