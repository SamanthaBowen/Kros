#ifndef Unicorn_Xr_Widgets_Cell_hpp
#define Unicorn_Xr_Widgets_Cell_hpp

#include <memory>

#include "Widget.hpp"
#include "Fencing/Corner.hpp"
#include "Fencing/Edge.hpp"
#include "Fencing/Face.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class Compartment :
		public Widget
	{
		public:
			Compartment(std::shared_ptr<Widget> inner);

			std::shared_ptr<Widget> GetInnerWidget() const;

			bool GetFenceVisible() const;
			void SetFenceVisible(bool fenceVisible);
		private:
			std::shared_ptr<Widget> mInner;
			bool mFenceVisible;

			std::shared_ptr<Fencing::Corner>
				mCornerX0Y0Z0, mCornerX0Y0Z1, mCornerX0Y1Z0, mCornerX0Y1Z1,
				mCornerX1Y0Z0, mCornerX1Y0Z1, mCornerX1Y1Z0, mCornerX1Y1Z1;

			std::shared_ptr<Fencing::Edge>
				mEdgeX0b00, mEdgeX0b01, mEdgeX0b10, mEdgeX0b11,
				mEdgeY0b00, mEdgeY0b01, mEdgeY0b10, mEdgeY0b11,
				mEdgeZ0b00, mEdgeZ0b01, mEdgeZ0b10, mEdgeZ0b11;

			std::shared_ptr<Fencing::Face>
				mFaceX0, mFaceX1,
				mFaceY0, mFaceY1,
				mFaceZ0, mFaceZ1;

			void HandleSizeChanged(const boost::qvm::vec<double, 3> &newSize);
	};
}
}
}

#endif
