#ifndef Kros_XrUi_Scenes_Shaders_ShaderStage_hpp
#define Kros_XrUi_Scenes_Shaders_ShaderStage_hpp

namespace Kros::XrUi::Scenes
{
	enum class ShaderStage
	{
		Vertex,
		TesselationControl,
		TesselationEvaluation,
		Geometry,
		Fragment,
		Compute,
	};
}

#endif
