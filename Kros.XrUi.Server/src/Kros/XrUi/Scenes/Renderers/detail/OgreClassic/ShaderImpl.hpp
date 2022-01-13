#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_ShaderImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_ShaderImpl_hpp

#include <OgreGpuProgram.h>

#include "Kros/XrUi/Scenes/Shaders/ShaderHandle.hpp"

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	struct ShaderImpl :
		public Scenes::ShaderImpl
	{
		const std::shared_ptr<Ogre::GpuProgram> GpuProgram;

		ShaderImpl(std::shared_ptr<Ogre::GpuProgram> gpuProgram);
	};
}

#endif
