#ifndef Unicorn_Xr_Input_VirtualKeyboard
#define Unicorn_Xr_Input_VirtualKeyboard

#include "Unicorn/Xr/Widgets/WrapperWidget.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearPanel.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Input
{
	class VirtualKeyboard :
		public Widgets::WrapperWidget<Widgets::Containers::LinearPanel>
	{
		public:
			VirtualKeyboard();
	};
}
}
}

#endif
