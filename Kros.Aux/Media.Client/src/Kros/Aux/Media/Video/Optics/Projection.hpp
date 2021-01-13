#ifndef Unicorn_Aux_Media_Video_Optics_Projection_hpp
#define Unicorn_Aux_Media_Video_Optics_Projection_hpp

namespace Unicorn::Aux::Media::Video::Optics
{
	//! \brief Represents a mapping between normalized image coordinates and the angle of projection.
	enum class Projection
	{
		Rectilinear,	//!< r = f*tan(θ)
		Stereographic,
		Equidistance,	//!< r = f*θ
		Equisolid,
		Orthographic,
	};
}

#endif
