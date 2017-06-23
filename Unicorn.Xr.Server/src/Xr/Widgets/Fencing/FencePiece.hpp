#ifndef Unicorn_Xr_Widgets_Fencing_FencePiece_hpp
#define Unicorn_Xr_Widgets_Fencing_FencePiece_hpp

#include <memory>
#include <string>

#include "../Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Fencing
{
	class FencePiece :
		public Widget
	{
		public:
			FencePiece();
			FencePiece(const Utils::Text::utf8 &name);
	};
}
}
}
}

#endif
