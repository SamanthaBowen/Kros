#ifndef Unicorn_Xr_Gestures_Push_hpp
#define Unicorn_Xr_Gestures_Push_hpp

#include <boost/signals2/signal.hpp>

#include "Gesture.hpp"
#include "Unicorn/Xr/Geometry/Ray.hpp"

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

			template <typename Func>
			boost::signals2::connection AddBoxChangedHandler(Func &&func) { return mBoxChanged.connect(func); }
			template <typename Func>
			void RemoveBoxChangedHandler(Func &&func) { mBoxChanged.disconnect(func); }
		protected:
			boost::signals2::signal<void (const Geometry::Box &oldBox, const Geometry::Box &newBox)> mBoxChanged;

			Geometry::Box mBox;
			boost::qvm::vec<double, 3> mDirection;

			Push(const std::shared_ptr<Viewers::Viewer> &viewer);
			Push(const std::shared_ptr<Viewers::Viewer> &viewer, const Geometry::Box &box, const boost::qvm::vec<double, 3> &direction);

			virtual void Propogate(std::shared_ptr<Entity> entity) override;
		private:
			bool PropogateImpl(std::shared_ptr<Entity> entity);
			void UntargetAll(std::shared_ptr<Entity> entity);
	};

	class AbsolutePush :
		public Push
	{
		public:
			AbsolutePush(const std::shared_ptr<Viewers::Viewer> &viewer);
			AbsolutePush(const std::shared_ptr<Viewers::Viewer> &viewer, const Geometry::Box &box, const boost::qvm::vec<double, 3> &direction);

			using Gesture::Unmake;

			void SetPose(const Pose &pose);
			void SetBox(const Geometry::Box &box);
			void SetDirection(const boost::qvm::vec<double, 3> &direction);
	};
}
}
}

#endif
