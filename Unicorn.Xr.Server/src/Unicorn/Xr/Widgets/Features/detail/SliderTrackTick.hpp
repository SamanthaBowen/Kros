#ifndef Unicorn_Xr_Widgets_Features_detail_SliderTrackTick_hpp
#define Unicorn_Xr_Widgets_Features_detail_SliderTrackTick_hpp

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
	class SliderTrackTick :
		public Entity
	{
		public:
			SliderTrackTick();
			explicit SliderTrackTick(Flow::ContentOrientation orientation);

			boost::qvm::vec<double, 3> GetSize();

			Flow::ContentOrientation GetOrientation() const;
			void SetFlowOrientation(Flow::ContentOrientation orientation);

			double GetWidth() const;
			void SetWidth(double width);
		private:
			Flow::ContentOrientation mOrientation;
			double mWidth;
			std::shared_ptr<Parts::Plane> mTop;
			std::shared_ptr<Parts::Plane> mTopLeft;
			std::shared_ptr<Parts::Plane> mTopRight;
			std::shared_ptr<Parts::Plane> mBack;
			std::shared_ptr<Parts::Plane> mBottomLeft;
			std::shared_ptr<Parts::Plane> mBottomRight;
			std::shared_ptr<Parts::Plane> mBottom;

			void UpdateParts();
	};
}
}
}
}
}

#endif
