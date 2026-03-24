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

#include "ShaderImpl.hpp"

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

OgreClassic::ShaderImpl::ShaderImpl(shared_ptr<Ogre::GpuProgram> gpuProgram) :
	Scenes::ShaderImpl(ToKros(gpuProgram->getType())),
	GpuProgram(move(gpuProgram))
{
}
