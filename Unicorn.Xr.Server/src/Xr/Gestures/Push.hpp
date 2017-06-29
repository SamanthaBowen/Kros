#ifndef Unicorn_Xr_Gestures_Push_hpp
#define Unicorn_Xr_Gestures_Push_hpp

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
	class Push :
		public Gesture
	{
		public:
			Geometry::Box GetBox() const;
			boost::qvm::vec<double, 3> GetDirection() const;
			Pose GetPose() const;
		protected:
			Geometry::Box mBox;
			boost::qvm::vec<double, 3> mDirection;

			Push();
			Push(const Geometry::Box &box, const boost::qvm::vec<double, 3> &direction);

			virtual void Propogate(std::shared_ptr<Entity> entity) override;
		private:
			bool PropogateImpl(std::shared_ptr<Entity> entity);
			void UntargetAll(std::shared_ptr<Entity> entity);
	};

	class AbsolutePush :
		public Push
	{
		public:
			AbsolutePush();
			AbsolutePush(const Geometry::Box &box, const boost::qvm::vec<double, 3> &direction);

			using Gesture::Unmake;

			void SetPose(const Pose &pose);
			void SetBox(const Geometry::Box &box);
			void SetDirection(const boost::qvm::vec<double, 3> &direction);
	};
}
}
}

#endif
