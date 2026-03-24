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

#include "GlyphMapMaterial.hpp"

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Shaders/GlslShader.hpp"
#include "Kros/XrUi/Scenes/Shaders/GraphicsProgram.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::Text2d;
using namespace Kros::XrUi::Scenes::Text2d::detail;

namespace
{
	GraphicsProgramHandle GenerateGraphicsProgram()
	{
		GlslShader vertexShader(ShaderStage::Vertex);
		vertexShader.Code =
			"#version 150" "\n"
			""
			"uniform mat4 wvp;"
			"uniform mat4 tex0mat;"
			""
			"in vec4 vertex;"
			"in vec2 uv0;"
			""
			"out vec2 tex0uv;"

			"void main()"
			"{"
				"gl_Position = wvp * vertex;"
				"tex0uv = (tex0mat * vec4(uv0, 0.0, 1.0)).xy;"
			"}";
		ShaderHandle vertexShaderHandle = Renderer::GetInstance()->MakeShader(move(vertexShader));

		GlslShader fragmentShader(ShaderStage::Fragment);
		fragmentShader.Code =
			"#version 150" "\n"
			""
			"uniform sampler2D tex0;"
			"uniform vec4 textColor;"
			""
			"in vec2 tex0uv;"
			""
			"out vec4 color;"

			"void main()"
			"{"
				"color = textColor * texture(tex0, tex0uv).rgba;"
			"}";
		ShaderHandle fragmentShaderHandle = Renderer::GetInstance()->MakeShader(move(fragmentShader));

		GraphicsProgram graphicsProgram;
		graphicsProgram.AttachShader(move(vertexShaderHandle));
		graphicsProgram.AttachShader(move(fragmentShaderHandle));
		graphicsProgram.SetSubparameter(Parameter::Wvp, "wvp");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Color / Attribute::TextureUnit, "tex0");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Color / Attribute::Transform, "tex0mat");
		graphicsProgram.SetSubparameter(Parameter::Surface / Attribute::Color, "textColor");

		return Renderer::GetInstance()->MakeGraphicsProgram(move(graphicsProgram));
	}

	GraphicsProgramHandle GetGraphicsProgram()
	{
		static const auto sResult = GenerateGraphicsProgram();

		return sResult;
	}
}

GlyphMapMaterial::GlyphMapMaterial
(
	shared_ptr<const GlyphMap> glyphMap, Colora color, CompositionState compositionState,
	PrimitiveFaces primitiveFaces
) :
	mGlyphMap(move(glyphMap)),
	mColor(color),
	mCompositionState(move(compositionState)),
	mPrimitiveFaces(primitiveFaces)
{
}

shared_ptr<const GlyphMap> GlyphMapMaterial::GetGlyphMap() const
{
	return mGlyphMap;
}

Colora GlyphMapMaterial::GetColor() const
{
	return mColor;
}

CompositionState GlyphMapMaterial::GetCompositionState() const
{
	return mCompositionState;
}

PrimitiveFaces GlyphMapMaterial::GetPrimitiveFaces() const
{
	return mPrimitiveFaces;
}

ForwardShadingMaterial GlyphMapMaterial::GetForwardShadingMaterial() const
{
	return
		ForwardShadingMaterial
		(
			{
				ForwardShadingMaterial::PassEntry
				{
					Pass { GetGraphicsProgram(), mPrimitiveFaces, GetCompositionState() }
				}
			},
			{
				{ Parameter::TextureUnitViews / Attribute::Color, GetGlyphMap()->GetTextureUnitView() },
				{ Parameter::Surface / Attribute::Color, GetColor() }
			}
		);
}
