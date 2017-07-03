#ifndef Unicorn_Xr_Widgets_Fencing_Fence_hpp
#define Unicorn_Xr_Widgets_Fencing_Fence_hpp

#include <boost/optional.hpp>

#include "../Widget.hpp"
#include "Corner.hpp"
#include "Edge.hpp"
#include "Face.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Fencing
{
	class Fence :
		public Widget
	{
		public:
			Fence();

			void SetHighlighted(bool highlighted);

			boost::optional<boost::qvm::vec<bool, 3>> GetCornerInfo(const std::shared_ptr<Entity> &corner) const;

			template <typename Func>
			boost::signals2::connection AddPieceGrabChangedHandler(Func &&func) { return mPieceGrabChangedHandler.connect(func); }
		private:
			boost::signals2::signal<void(std::shared_ptr<Gestures::Grab> grab, bool grabbed)> mPieceGrabChangedHandler;

			std::shared_ptr<Corner>
				mCornerX0Y0Z0, mCornerX0Y0Z1, mCornerX0Y1Z0, mCornerX0Y1Z1,
				mCornerX1Y0Z0, mCornerX1Y0Z1, mCornerX1Y1Z0, mCornerX1Y1Z1;

			std::shared_ptr<Edge>
				mEdgeX0b00, mEdgeX0b01, mEdgeX0b10, mEdgeX0b11,
				mEdgeY0b00, mEdgeY0b01, mEdgeY0b10, mEdgeY0b11,
				mEdgeZ0b00, mEdgeZ0b01, mEdgeZ0b10, mEdgeZ0b11;

			std::shared_ptr<Face>
				mFaceX0, mFaceX1,
				mFaceY0, mFaceY1,
				mFaceZ0, mFaceZ1;

			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
	};
}
}
}
}

#endif
