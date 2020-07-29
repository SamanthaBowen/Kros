#ifndef Unicorn_Aux_Media_Video_Optics_OpticalView_hpp
#define Unicorn_Aux_Media_Video_Optics_OpticalView_hpp

#include <Unicorn/Utils/Geometry/Pose.hpp>

#include "ViewOpticsState.hpp"

namespace Unicorn::Aux::Media::Video::Optics
{
	struct OpticalView
	{
		Utils::Geometry::Pose Pose;
		ViewOpticsState State;
	};
}

#endif
