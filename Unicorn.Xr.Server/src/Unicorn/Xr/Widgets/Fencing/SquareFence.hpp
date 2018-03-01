#ifndef Unicorn_Xr_Widgets_Fencing_SquareFence_hpp
#define Unicorn_Xr_Widgets_Fencing_SquareFence_hpp

#include <boost/optional.hpp>

#include "Corner.hpp"
#include "Edge.hpp"
#include "Face.hpp"
#include "Fence.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Fencing
{
	class SquareFence :
		public Fence
	{
		public:
			SquareFence();

			virtual void SetHighlighted(bool highlighted) override final;
			virtual boost::optional<boost::qvm::vec<bool, 3>> GetCornerInfo(const std::shared_ptr<Entity> &corner) const override final;
		private:
			std::shared_ptr<Corner>
				mCornerX0Y0, mCornerX0Y1,
				mCornerX1Y0, mCornerX1Y1;

			std::shared_ptr<Edge>
				mEdgeX0, mEdgeX1,
				mEdgeY0, mEdgeY1;

			std::shared_ptr<Face> mFaceFront, mFaceBack;

			virtual void HandleThemeChanged() override;
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;

			void UpdateFence();
	};
}
}
}
}

#endif
