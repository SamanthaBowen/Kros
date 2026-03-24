/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "GraphicsProgramImpl.hpp"

#include "../../OgreClassicRenderer.hpp"
#include "ShaderImpl.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes::detail;

namespace
{
	shared_ptr<Ogre::GpuProgram> GetGpuProgram(const std::shared_ptr<OgreClassic::ShaderImpl>& impl)
	{
		if (impl)
			return impl->GpuProgram;
		else
			return nullptr;
	}
}

OgreClassic::GraphicsProgramImpl::GraphicsProgramImpl(OgreClassicRenderer* renderer, GraphicsProgram graphicsProgram) :
	VertexProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetVertexShader())))),
	HullProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetTesselationControlShader())))),
	DomainProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetTesselationEvaluationShader())))),
	GeometryProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetGeometryShader())))),
	FragmentProgram(GetGpuProgram(renderer->GetImpl(move(graphicsProgram.GetFragmentShader())))),
	SubparameterParams(move(graphicsProgram.GetUniformNamesBySubparameter()))
{
}
