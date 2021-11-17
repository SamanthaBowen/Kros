#include "OgreClassicGraphicsProgramImpl.hpp"

#include "../OgreClassicRenderer.hpp"
#include "OgreClassicShaderImpl.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes::detail;

namespace
{
	shared_ptr<Ogre::GpuProgram> GetGpuProgram(const std::shared_ptr<OgreClassicShaderImpl>& impl)
	{
		if (impl)
			return impl->GpuProgram;
		else
			return nullptr;
	}
}

OgreClassicGraphicsProgramImpl::OgreClassicGraphicsProgramImpl(OgreClassicRenderer* renderer, GraphicsProgram graphicsProgram) :
	VertexProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetVertexShader())))),
	HullProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetTesselationControlShader())))),
	DomainProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetTesselationEvaluationShader())))),
	GeometryProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetGeometryShader())))),
	FragmentProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetFragmentShader())))),
	SubparameterParams(move(graphicsProgram.GetUniformNamesBySubparameter()))
{
}
