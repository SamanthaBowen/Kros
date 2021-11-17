#include "OgreClassicShaderImpl.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

namespace
{
	ShaderStage ToKros(Ogre::GpuProgramType ogre)
	{
		switch (ogre)
		{
			case Ogre::GpuProgramType::GPT_VERTEX_PROGRAM:
				return ShaderStage::Vertex;
			case Ogre::GpuProgramType::GPT_HULL_PROGRAM:
				return ShaderStage::TesselationControl;
			case Ogre::GpuProgramType::GPT_DOMAIN_PROGRAM:
				return ShaderStage::TesselationEvaluation;
			case Ogre::GpuProgramType::GPT_GEOMETRY_PROGRAM:
				return ShaderStage::Geometry;
			case Ogre::GpuProgramType::GPT_FRAGMENT_PROGRAM:
				return ShaderStage::Fragment;
			case Ogre::GpuProgramType::GPT_COMPUTE_PROGRAM:
				return ShaderStage::Compute;
		}
	}
}

OgreClassicShaderImpl::OgreClassicShaderImpl(shared_ptr<Ogre::GpuProgram> gpuProgram) :
	ShaderImpl(ToKros(gpuProgram->getType())),
	GpuProgram(move(gpuProgram))
{
}
