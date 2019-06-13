#ifndef Unicorn_Xr_Input_Skeletons_EndSite_hpp
#define Unicorn_Xr_Input_Skeletons_EndSite_hpp

#include "Site.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class EndSite final :
		public Site
	{
		public:
			virtual ~EndSite() override = default;
	};
}

#endif
