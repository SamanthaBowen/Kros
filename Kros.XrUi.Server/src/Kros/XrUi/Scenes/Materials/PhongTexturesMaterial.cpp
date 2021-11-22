#include "PhongTexturesMaterial.hpp"

#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Shaders/GlslShader.hpp"
#include "Kros/XrUi/Scenes/Shaders/GraphicsProgram.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

PhongTexturesMaterial::PhongTexturesMaterial
(
	shared_ptr<TextureUnitView> normal,
	shared_ptr<TextureUnitView> emissive,
	shared_ptr<TextureUnitView> ambient,
	shared_ptr<TextureUnitView> diffuse,
	shared_ptr<TextureUnitView> specular,
	double specularShininess
) :
	mNormal(move(normal)),
	mEmissive(move(emissive)),
	mAmbient(move(ambient)),
	mDiffuse(move(diffuse)),
	mSpecular(move(specular)),
	mSpecularShininess(specularShininess)
{
}

namespace
{
	GraphicsProgramHandle GeneratePrePhongGraphicsProgram()
	{
		GlslShader vertexShader(ShaderStage::Vertex);
		vertexShader.Code =
			"#version 150" "\n"
			""
			"uniform mat4 wvp;"
			"uniform mat4 texEmissiveMat;"
			"uniform mat4 texAmbientMat;"
			""
			"in vec4 vertex;"
			"in vec2 uv0;"
			""
			"out vec2 texEmissiveUv;"
			"out vec2 texAmbientUv;"
			""
			"void main()"
			"{"
				"gl_Position = wvp * vertex;"
				"texEmissiveUv = (texEmissiveMat * vec4(uv0, 0.0, 1.0)).xy;"
				"texAmbientUv = (texAmbientMat * vec4(uv0, 0.0, 1.0)).xy;"
			"}";
		ShaderHandle vertexShaderHandle = Renderer::GetInstance()->MakeShader(move(vertexShader));

		GlslShader fragmentShader(ShaderStage::Fragment);
		fragmentShader.Code =
			"#version 150" "\n"
			""
			"uniform sampler2D texEmissive;"
			"uniform sampler2D texAmbient;"
			"uniform vec4 lightAmbient;"
			""
			"in vec2 texEmissiveUv;"
			"in vec2 texAmbientUv;"
			""
			"out vec4 color;"
			""
			"vec4 Blend(vec4 under, vec4 over)"
			"{"
				"float alpha = over.a + (1.0 - over.a) * under.a;"
				"vec3 rgb = ((over.a * over.rgb) + (under.a * under.rgb))/alpha;"
				""
				"return vec4(rgb, alpha);"
			"}"
			""
			"void main()"
			"{"
				"vec4 surfaceEmissive = texture(texEmissive, texEmissiveUv).rgba;"
				"vec4 surfaceAmbient = texture(texAmbient, texAmbientUv).rgba;"
				""
				"color = Blend(lightAmbient * surfaceAmbient, surfaceEmissive);"
			"}";
		ShaderHandle fragmentShaderHandle = Renderer::GetInstance()->MakeShader(move(fragmentShader));

		GraphicsProgram graphicsProgram;
		graphicsProgram.AttachShader(move(vertexShaderHandle));
		graphicsProgram.AttachShader(move(fragmentShaderHandle));
		graphicsProgram.SetSubparameter(Parameter::Wvp, "wvp");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Emissive / Attribute::TextureUnit, "texEmissive");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Ambient / Attribute::TextureUnit, "texAmbient");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Emissive / Attribute::Transform, "texEmissiveMat");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Ambient / Attribute::Transform, "texAmbientMat");
		graphicsProgram.SetSubparameter(Parameter::Light / Attribute::Ambient, "lightAmbient");

		return Renderer::GetInstance()->MakeGraphicsProgram(move(graphicsProgram));
	}

	GraphicsProgramHandle GeneratePerLightGraphicsProgram()
	{
		GlslShader vertexShader(ShaderStage::Vertex);
		vertexShader.Code =
			"#version 150" "\n"
			""
			"uniform mat4 wvp;"
			"uniform mat4 wv;"
			"uniform mat4 texNormalMat;"
			"uniform mat4 texDiffuseMat;"
			"uniform mat4 texSpecularColorMat;"
			""
			"in vec4 vertex;"
			"in vec2 uv0;"
			""
			"out vec4 fragPosition;"
			"out vec2 texNormalUv;"
			"out vec2 texDiffuseUv;"
			"out vec2 texSpecularColorUv;"
			""
			"void main()"
			"{"
				"gl_Position = wvp * vertex;"
				"fragPosition = wv * vertex;"
				"texNormalUv = (texNormalMat * vec4(uv0, 0.0, 1.0)).xy;"
				"texDiffuseUv = (texDiffuseMat * vec4(uv0, 0.0, 1.0)).xy;"
				"texSpecularColorUv = (texSpecularColorMat * vec4(uv0, 0.0, 1.0)).xy;"
			"}";
		ShaderHandle vertexShaderHandle = Renderer::GetInstance()->MakeShader(move(vertexShader));

		GlslShader fragmentShader(ShaderStage::Fragment);
		fragmentShader.Code =
			"#version 150" "\n"
			""
			"uniform mat4 normalMatrix;"
			""
			"uniform sampler2D texNormal;"
			"uniform sampler2D texDiffuse;"
			"uniform sampler2D texSpecularColor;"
			"uniform float surfaceShininess;"
			""
			"uniform vec4 lightDiffuse;"
			"uniform vec4 lightSpecular;"
			"uniform vec4 lightAttenuation;"
			"uniform vec4 lightPosition;"
			""
			"in vec4 fragPosition;"
			"in vec2 texNormalUv;"
			"in vec2 texDiffuseUv;"
			"in vec2 texSpecularColorUv;"
			""
			"out vec4 color;"
			""
			"vec4 Blend(vec4 under, vec4 over)"
			"{"
				"float alpha = over.a + (1.0 - over.a) * under.a;"
				"vec3 rgb = ((over.a * over.rgb) + (under.a * under.rgb))/alpha;"
				""
				"return vec4(rgb, alpha);"
			"}"
			""
			"void main()"
			"{"
				"vec4 normal = vec4(texture(texNormal, texNormalUv).xyz - vec3(0.5, 0.5, 0.5), 0.0);"
				"vec4 fragNormal = normalize(normalMatrix * normal);"
				"vec4 surfaceDiffuse = texture(texDiffuse, texDiffuseUv).rgba;"
				"vec4 surfaceSpecular = texture(texSpecularColor, texSpecularColorUv).rgba;"
				""
				"vec4 lightOffset = lightPosition - fragPosition;"
				"float dist = length(lightOffset);"
				"float attenuation = 1.0 / (lightAttenuation.y + lightAttenuation.z*dist + lightAttenuation.w*dist*dist);"
				"vec4 lightOffsetDir = normalize(lightOffset);"
				"vec4 reflection = reflect(-lightOffsetDir, fragNormal);"
				"vec4 viewerDir = vec4(-normalize(fragPosition.xyz), 0.0);"
				""
				"vec4 diffuse = lightDiffuse*surfaceDiffuse * max(dot(lightOffsetDir, fragNormal), 0.0);"
				"vec4 specular = lightSpecular*surfaceSpecular * pow(max(dot(reflection, viewerDir), 0.0), surfaceShininess);"
				""
				"color = attenuation * Blend(diffuse, specular);"
			"}";
		ShaderHandle fragmentShaderHandle = Renderer::GetInstance()->MakeShader(move(fragmentShader));

		GraphicsProgram graphicsProgram;
		graphicsProgram.AttachShader(move(vertexShaderHandle));
		graphicsProgram.AttachShader(move(fragmentShaderHandle));
		graphicsProgram.SetSubparameter(Parameter::Wvp, "wvp");
		graphicsProgram.SetSubparameter(Parameter::Wv, "wv");
		graphicsProgram.SetSubparameter(Parameter::InverseTransposeWv, "normalMatrix");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Normal / Attribute::TextureUnit, "texNormal");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Diffuse / Attribute::TextureUnit, "texDiffuse");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::SpecularColor / Attribute::TextureUnit, "texSpecularColor");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Normal / Attribute::Transform, "texNormalMat");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Diffuse / Attribute::Transform, "texDiffuseMat");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::SpecularColor / Attribute::Transform, "texSpecularColorMat");
		graphicsProgram.SetSubparameter(Parameter::Surface / Attribute::SpecularShininess, "surfaceShininess");
		graphicsProgram.SetSubparameter(Parameter::Light / Attribute::Diffuse, "lightDiffuse");
		graphicsProgram.SetSubparameter(Parameter::Light / Attribute::SpecularColor, "lightSpecular");
		graphicsProgram.SetSubparameter(Parameter::Light / Attribute::RangeAndAttenuation, "lightAttenuation");
		graphicsProgram.SetSubparameter(Parameter::Light / Attribute::PositionInViewSpace, "lightPosition");

		return Renderer::GetInstance()->MakeGraphicsProgram(move(graphicsProgram));
	}

	GraphicsProgramHandle GetPrePhongGraphicsProgram()
	{
		static const auto sResult = GeneratePrePhongGraphicsProgram();

		return sResult;
	}

	GraphicsProgramHandle GetPerLightGraphicsProgram()
	{
		static const auto sResult = GeneratePerLightGraphicsProgram();

		return sResult;
	}
}

ForwardShadingMaterial PhongTexturesMaterial::GetForwardShadingMaterial() const
{
	CompositionState prePhongCompositionState = CompositionState::Opaque;

	return
		ForwardShadingMaterial
		(
			{
				ForwardShadingMaterial::PassEntry
				{
					Pass { GetPrePhongGraphicsProgram(), prePhongCompositionState }
				},
				ForwardShadingMaterial::PassEntry
				{
					Pass { GetPerLightGraphicsProgram(), CompositionState::Add },
					1
				}
			},
			{
				{ Parameter::TextureUnitViews / Attribute::Normal, GetNormal() },
				{ Parameter::TextureUnitViews / Attribute::Emissive, GetEmissive() },
				{ Parameter::TextureUnitViews / Attribute::Ambient, GetAmbient() },
				{ Parameter::TextureUnitViews / Attribute::Diffuse, GetDiffuse() },
				{ Parameter::TextureUnitViews / Attribute::SpecularColor, GetSpecular() },
				{ Parameter::Surface / Attribute::SpecularShininess, GetSpecularShininess() }
			}
		);
}

shared_ptr<Ogre::Material> PhongTexturesMaterial::GenerateOgreMaterial() const
{
	static size_t index = 0;

	string materialName = "Kros_XrUi_Mat_PhongTextures_";
	materialName += to_string(index++);
	
	auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
	const auto t0 = mat->getTechnique(0);

	const auto prephong = t0->getPass(0);
	prephong->setVertexProgram("PrephongTex_v");
	prephong->setFragmentProgram("PrephongTex_f");

	mEmissive->AddOgre(mat, 0, prephong->getIndex());
	mAmbient->AddOgre(mat, 0, prephong->getIndex());

	const auto phong = t0->createPass();
	phong->setIlluminationStage(Ogre::IS_PER_LIGHT);
	phong->setIteratePerLight(true);
	phong->setSceneBlending(Ogre::SBT_ADD);
	phong->setVertexProgram("PhongTex_v");
	phong->setFragmentProgram("PhongTex_f");
	phong->setShininess(mSpecularShininess);

	mNormal->AddOgre(mat, 0, phong->getIndex());
	mDiffuse->AddOgre(mat, 0, phong->getIndex());
	mSpecular->AddOgre(mat, 0, phong->getIndex());
	
	return mat;
}

shared_ptr<Ogre::Material> PhongTexturesMaterial::GetOgreMaterial() const
{
	return GetForwardShadingMaterial().GetOgreMaterial();

	// TODO: Internal MaterialHandle?
	static unordered_map<PhongTexturesMaterial, shared_ptr<Ogre::Material>> sMaterials;

	if (sMaterials.count(*this))
		return sMaterials.at(*this);
	else
		return sMaterials.emplace(*this, GenerateOgreMaterial()).first->second;
}
