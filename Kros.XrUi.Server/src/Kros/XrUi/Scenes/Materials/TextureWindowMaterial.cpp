#include "TextureWindowMaterial.hpp"

#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Shaders/GlslShader.hpp"
#include "Kros/XrUi/Scenes/Shaders/GraphicsProgram.hpp"
#include "ForwardShadingMaterial.hpp"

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
	unordered_map<TextureWindowMaterial, weak_ptr<Ogre::Material>> gMaterials;
}

shared_ptr<Ogre::Material> TextureWindowMaterial::GetOgreMaterial() const
{
	if (gMaterials.count(*this))
	{
		if (const auto mat = gMaterials.at(*this).lock())
			return mat;
		else
			gMaterials.erase(*this);
	}

	vector<TextureWindowMaterial> keysToRemove;

	for (const auto& matByKey : gMaterials)
	{
		if (matByKey.second.expired())
			keysToRemove.push_back(matByKey.first);
	}

	for (const auto& key : keysToRemove)
		gMaterials.erase(key);

	const auto mat = GenerateOgreMaterial();
	gMaterials.emplace(*this, mat);
	return mat;
}

shared_ptr<Ogre::Material> TextureWindowMaterial::GenerateOgreMaterial() const
{
	// TODO: No culling.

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
	graphicsProgram.SetSubparameter(Parameter::TextureUnits / Attribute::Color, "tex0");

	GraphicsProgramHandle graphicsProgramHandle =
		Renderer::GetInstance()->MakeGraphicsProgram(move(graphicsProgram));

	ForwardShadingMaterial forwardShading
		(
			{
				ForwardShadingMaterial::PassEntry
				{
					Pass { move(graphicsProgramHandle), PrimitiveFaces::Both, CompositionState::Opaque }
				}
			},
			{
				{ Parameter::TextureUnits / Attribute::Color, mTextureUnitView }
			}
		);

	return forwardShading.GetOgreMaterial();

	/*
	string materialName = "Kros_XrUi_Mat_UnlitTexture_";
	materialName += to_string(uintptr_t(mTextureUnitView.get()));
	
	auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	auto p0 = mat->getTechnique(0)->getPass(0);
	mTextureUnitView->AddOgre(mat, 0, 0);
	p0->setIlluminationStage(Ogre::IS_AMBIENT);
	p0->setVertexProgram("LayerPreview_v");
	p0->setFragmentProgram("LayerPreview_f");
	p0->setCullingMode(Ogre::CullingMode::CULL_NONE);
	p0->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
	p0->setDepthWriteEnabled(false);

	return mat;
	*/
}
