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

#include "TextureWindowMaterial.hpp"

#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Shaders/GlslShader.hpp"
#include "Kros/XrUi/Scenes/Shaders/GraphicsProgram.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

TextureWindowMaterial::TextureWindowMaterial() :
	TextureWindowMaterial(make_shared<TextureUnitView>())
{
}

shared_ptr<TextureUnitView> TextureWindowMaterial::GetTextureUnitView() const
{
	return mTextureUnitView;
}

namespace
{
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
			"uniform float viewportWidth;"
			"uniform float viewportHeight;"
			"uniform sampler2D tex0;"
			""
			"out vec4 color;"
			""
			"void main()"
			"{"
			"	color = texture(tex0, vec2(gl_FragCoord.x / viewportWidth, gl_FragCoord.y / viewportHeight)).rgba;"
			"}";
		ShaderHandle fragmentShaderHandle = Renderer::GetInstance()->MakeShader(move(fragmentShader));

		GraphicsProgram graphicsProgram;
		graphicsProgram.AttachShader(move(vertexShaderHandle));
		graphicsProgram.AttachShader(move(fragmentShaderHandle));
		graphicsProgram.SetSubparameter(Parameter::Wvp, "wvp");
		graphicsProgram.SetSubparameter(Parameter::ViewportSize / Attribute::X, "viewportWidth");
		graphicsProgram.SetSubparameter(Parameter::ViewportSize / Attribute::Y, "viewportHeight");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Color / Attribute::TextureUnit, "tex0");

		return Renderer::GetInstance()->MakeGraphicsProgram(move(graphicsProgram));
	}

	GraphicsProgramHandle GetGraphicsProgram()
	{
		static GraphicsProgramHandle sGraphicsProgram = GenerateGraphicsProgram();

		return sGraphicsProgram;
	}
}

ForwardShadingMaterial TextureWindowMaterial::GetForwardShadingMaterial() const
{
	return
		ForwardShadingMaterial
		(
			{
				ForwardShadingMaterial::PassEntry
				{
					Pass { GetGraphicsProgram(), PrimitiveFaces::Both, CompositionState::Opaque }
				}
			},
			{
				{ Parameter::TextureUnitViews / Attribute::Color, mTextureUnitView }
			}
		);
}
