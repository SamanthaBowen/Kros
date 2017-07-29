#ifndef Unicorn_Xr_Widgets_Features_detail_SliderHandle_hpp
#define Unicorn_Xr_Widgets_Features_detail_SliderHandle_hpp

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Flow/ContentOrientation.hpp"
#include "Unicorn/Xr/Parts/Cube.hpp"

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
	class SliderHandle :
		public Entity
	{
		public:
			SliderHandle();

			const boost::qvm::vec<double, 3> &GetSize();

			Flow::ContentOrientation GetOrientation() const;
			void SetFlowOrientation(Flow::ContentOrientation orientation);
		private:
			Flow::ContentOrientation mOrientation;
			std::shared_ptr<Parts::Cube> mCube;

			virtual void HandleThemeChanged() override;
			void UpdateParts();
	};
}
}
}
}
}

#endif
