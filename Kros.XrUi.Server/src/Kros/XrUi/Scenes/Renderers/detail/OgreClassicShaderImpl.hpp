#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassicShaderImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassicShaderImpl_hpp

#include <OgreGpuProgram.h>

#include "Kros/XrUi/Scenes/Shaders/ShaderHandle.hpp"

namespace Kros::XrUi::Scenes::detail
{
	struct OgreClassicShaderImpl :
		public ShaderImpl
	{
		const std::shared_ptr<Ogre::GpuProgram> GpuProgram;

		OgreClassicShaderImpl(std::shared_ptr<Ogre::GpuProgram> gpuProgram);
	};
}

#endif
