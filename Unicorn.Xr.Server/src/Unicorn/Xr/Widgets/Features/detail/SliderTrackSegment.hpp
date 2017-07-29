#ifndef Unicorn_Xr_Widgets_Features_detail_SliderTrackSegment_hpp
#define Unicorn_Xr_Widgets_Features_detail_SliderTrackSegment_hpp

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Flow/ContentOrientation.hpp"
#include "Unicorn/Xr/Parts/Plane.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
namespace detail
{
	class SliderTrackSegment :
		public Entity
	{
		public:
			SliderTrackSegment(Flow::ContentOrientation orientation);

			Flow::ContentOrientation GetOrientation() const;
			void SetFlowOrientation(Flow::ContentOrientation orientation);

			double GetLength() const;
			void SetLength(double length);
		private:
			Flow::ContentOrientation mOrientation;
			double mLength;
			std::shared_ptr<Parts::Plane> mBack;
			std::shared_ptr<Parts::Plane> mEdge0;
			std::shared_ptr<Parts::Plane> mEdge1;

			void UpdateParts();
	};
}
}
}
}
}

#endif
