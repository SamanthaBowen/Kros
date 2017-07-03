#ifndef Unicorn_Xr_Viewers_Viewer_hpp
#define Unicorn_Xr_Viewers_Viewer_hpp

#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Viewers
{
	class Viewer :
		public Entity
	{
		public:
			Viewer();
			Viewer(const Utils::Text::utf8 &name);

			void LookAt(boost::qvm::vec<double, 3> absoluteTarget);
	};
}
}
}

#endif
