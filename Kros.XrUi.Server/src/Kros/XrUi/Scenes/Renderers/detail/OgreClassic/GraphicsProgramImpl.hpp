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

#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_GraphicsProgramImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_GraphicsProgramImpl_hpp

#include <OgreGpuProgram.h>

#include "Kros/XrUi/Scenes/Shaders/GraphicsProgram.hpp"
#include "Kros/XrUi/Scenes/Shaders/GraphicsProgramHandle.hpp"
#include "Kros/XrUi/Scenes/Shaders/Subparameter.hpp"

namespace Kros::XrUi::Scenes
{
	class OgreClassicRenderer;
}

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	struct GraphicsProgramImpl :
		public Scenes::GraphicsProgramImpl
	{
		const std::shared_ptr<Ogre::GpuProgram> VertexProgram;
		const std::shared_ptr<Ogre::GpuProgram> HullProgram;
		const std::shared_ptr<Ogre::GpuProgram> DomainProgram;
		const std::shared_ptr<Ogre::GpuProgram> GeometryProgram;
		const std::shared_ptr<Ogre::GpuProgram> FragmentProgram;
		const std::unordered_map<Subparameter, std::string> SubparameterParams;

		GraphicsProgramImpl(OgreClassicRenderer* renderer, GraphicsProgram graphicsProgram);

		const std::shared_ptr<Ogre::GpuProgram>& GetProgram(ShaderStage stage) const;
	};

	inline const std::shared_ptr<Ogre::GpuProgram>& GraphicsProgramImpl::GetProgram(ShaderStage stage) const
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
