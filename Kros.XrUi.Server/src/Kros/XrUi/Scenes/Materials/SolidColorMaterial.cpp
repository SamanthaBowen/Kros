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

#include "SolidColorMaterial.hpp"

#include <unordered_map>

#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Shaders/GlslShader.hpp"
#include "Kros/XrUi/Scenes/Shaders/GraphicsProgram.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Scenes;

namespace
{
	Ogre::ColourValue ToOgre(Colora color)
	{
		return Ogre::ColourValue(color.Red, color.Green, color.Blue, color.Alpha);
	}
	
	GraphicsProgramHandle GenerateGraphicsProgram()
	{
		GlslShader vertexShader(ShaderStage::Vertex);
		vertexShader.Code =
			"#version 150" "\n"
			""
			"uniform mat4 wvp;"
			""
			"in vec4 vertex;"
			""
			"void main()"
			"{"
			"	gl_Position = wvp * vertex;"
			"}";
		ShaderHandle vertexShaderHandle = Renderer::GetInstance()->MakeShader(move(vertexShader));

		GlslShader fragmentShader(ShaderStage::Fragment);
		fragmentShader.Code =
			"#version 150" "\n"
			""
			"uniform vec4 surfaceEmissive;"
			""
			"out vec4 color;"
			""
			"void main()"
			"{"
			"	color = surfaceEmissive;"
			"}";
		ShaderHandle fragmentShaderHandle = Renderer::GetInstance()->MakeShader(move(fragmentShader));

		GraphicsProgram graphicsProgram;
		graphicsProgram.AttachShader(move(vertexShaderHandle));
		graphicsProgram.AttachShader(move(fragmentShaderHandle));
		graphicsProgram.SetSubparameter(Parameter::Wvp, "wvp");
		graphicsProgram.SetSubparameter(Parameter::Surface / Attribute::Emissive, "surfaceEmissive");

		return Renderer::GetInstance()->MakeGraphicsProgram(move(graphicsProgram));
	}

	GraphicsProgramHandle GetGraphicsProgram()
	{
		static GraphicsProgramHandle sGraphicsProgram = GenerateGraphicsProgram();

		return sGraphicsProgram;
	}
}

ForwardShadingMaterial SolidColorMaterial::GetForwardShadingMaterial() const
{
	const auto compositionState =
		(GetColor().Alpha < 0.9375) ? CompositionState::Transparent : CompositionState::Opaque;

	return
		ForwardShadingMaterial
		(
			{
				ForwardShadingMaterial::PassEntry
				{
					Pass { GetGraphicsProgram(), PrimitiveFaces::Front, compositionState }
				}
			},
			{
				{ Parameter::Surface / Attribute::Emissive, GetColor() }
			}
		);
}
