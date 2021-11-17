#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassicGraphicsProgramImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassicGraphicsProgramImpl_hpp

#include <OgreGpuProgram.h>

#include "Kros/XrUi/Scenes/Shaders/GraphicsProgram.hpp"
#include "Kros/XrUi/Scenes/Shaders/GraphicsProgramHandle.hpp"
#include "Kros/XrUi/Scenes/Shaders/Subparameter.hpp"

namespace Kros::XrUi::Scenes
{
	class OgreClassicRenderer;
}

namespace Kros::XrUi::Scenes::detail
{
	struct OgreClassicGraphicsProgramImpl :
		public GraphicsProgramImpl
	{
		const std::shared_ptr<Ogre::GpuProgram> VertexProgram;
		const std::shared_ptr<Ogre::GpuProgram> HullProgram;
		const std::shared_ptr<Ogre::GpuProgram> DomainProgram;
		const std::shared_ptr<Ogre::GpuProgram> GeometryProgram;
		const std::shared_ptr<Ogre::GpuProgram> FragmentProgram;
		const std::unordered_map<Subparameter, std::string> SubparameterParams;

		OgreClassicGraphicsProgramImpl(OgreClassicRenderer* renderer, GraphicsProgram graphicsProgram);

		const std::shared_ptr<Ogre::GpuProgram>& GetProgram(ShaderStage stage) const;
	};

	inline const std::shared_ptr<Ogre::GpuProgram>& OgreClassicGraphicsProgramImpl::GetProgram(ShaderStage stage) const
	{
		switch (stage)
		{
			case ShaderStage::Vertex:
				return VertexProgram;
			case ShaderStage::TesselationControl:
				return HullProgram;
			case ShaderStage::TesselationEvaluation:
				return DomainProgram;
			case ShaderStage::Geometry:
				return GeometryProgram;
			case ShaderStage::Fragment:
				return FragmentProgram;
			case ShaderStage::Compute:
				throw std::invalid_argument("Graphics programs don't have a computer shader.");
		}
	}
}

#endif
