#ifndef Unicorn_Xr_Gestures_Pointing_hpp
#define Unicorn_Xr_Gestures_Pointing_hpp

#include <boost/signals2/signal.hpp>

#include "../Geometry/Ray.hpp"
#include "../Entity.hpp"

#include "Gesture.hpp"
#include "RelativeGesture.hpp"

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
			Pointing();

			virtual Geometry::Ray GetRay() const = 0;

			template <typename F>
			boost::signals2::connection AddRayChangedHandler(F &&handler)
			{
				return mRayChanged.connect(handler);
			}
		protected:
			boost::signals2::scoped_connection mUnmadeConnection;

			boost::signals2::signal<void (const Geometry::Ray &oldRay, const Geometry::Ray &newRay)> mRayChanged;

			virtual std::shared_ptr<Gesture> RelativeTo(std::shared_ptr<Entity> entity) override;
	};

	class AbsolutePointing :
		public Pointing
	{
		public:
			AbsolutePointing(Geometry::Ray &&ray);

			virtual Geometry::Ray GetRay() const override;
			void SetRay(const Geometry::Ray &ray);
		private:
			Geometry::Ray mRay;
			std::shared_ptr<Entity> mTarget;
	};

	class RelativePointing :
		public RelativeGesture<Pointing>
	{
		friend class Pointing;

		public:
			RelativePointing(std::shared_ptr<Pointing> baseGesture, std::shared_ptr<Entity> entity);

			virtual Geometry::Ray GetRay() const override;
		private:
			boost::signals2::scoped_connection mBaseRayChangedConnection;

			static Geometry::Ray Transform(const Pose &pose, const Geometry::Ray &ray);

			virtual void HandleUnmade() override;
			virtual void HandleEntityPoseChanged(const Pose &oldPose, const Pose &newPose) override;

			void OnRayChanged(const Geometry::Ray &oldRay, const Geometry::Ray &newRay);
			bool Check();
	};
}
}
}

#endif
