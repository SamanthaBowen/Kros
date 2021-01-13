#ifndef Kros_XrUi_Input_Skeletons_EndSite_hpp
#define Kros_XrUi_Input_Skeletons_EndSite_hpp

#include "Site.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	//! \brief Represents a end site (such as a finger tip) of the Skeleton.
	class EndSite final :
		public Site
	{
		public:
			virtual ~EndSite() override = default;
	};
}

#endif
