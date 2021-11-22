#include "PhongMaterial.hpp"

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
	GraphicsProgramHandle GeneratePrePhongGraphicsProgram()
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
			"uniform vec4 surfaceAmbient;"
			"uniform vec4 lightAmbient;"
			""
			"out vec4 color;"
			""
			//"vec4 Blend(vec4 under, vec4 over)"
			//"{"
			//"	float alpha = over.a + (1.0 - over.a) * under.a;"
			//"	vec3 rgb = ((over.a * over.rgb) + ((1.0 - over.a) * under.a * under.rgb))/alpha;"
			//""
			//"	return vec4(rgb, alpha);"
			//"}"
			""
			"void main()"
			"{"
			// TODO: Use blending and fix style colors to compensate.
			//color = Blend(lightAmbient * surfaceAmbient, surfaceEmissive);
			"	color = lightAmbient * surfaceAmbient + surfaceEmissive;"
			"}";
		ShaderHandle fragmentShaderHandle = Renderer::GetInstance()->MakeShader(move(fragmentShader));

		GraphicsProgram graphicsProgram;
		graphicsProgram.AttachShader(move(vertexShaderHandle));
		graphicsProgram.AttachShader(move(fragmentShaderHandle));
		graphicsProgram.SetSubparameter(Parameter::Wvp, "wvp");
		graphicsProgram.SetSubparameter(Parameter::Surface / Attribute::Emissive, "surfaceEmissive");
		graphicsProgram.SetSubparameter(Parameter::Surface / Attribute::Ambient, "surfaceAmbient");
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
			"uniform mat4 normalMatrix;"
			""
			"in vec4 vertex;"
			"in vec4 normal;"
			""
			"out vec4 fragPosition;"
			"out vec4 fragNormal;"
			""
			"void main()"
			"{"
			"	gl_Position = wvp * vertex;"
			"	fragPosition = wv * vertex;"
			"	fragNormal = normalize(normalMatrix * normal);"
			"}";
		ShaderHandle vertexShaderHandle = Renderer::GetInstance()->MakeShader(move(vertexShader));

		GlslShader fragmentShader(ShaderStage::Fragment);
		fragmentShader.Code =
			"#version 150" "\n"
			""
			"uniform mat4 wv;"
			""
			"uniform vec4 surfaceDiffuse;"
			"uniform vec4 surfaceSpecular;"
			"uniform float surfaceShininess;"
			""
			"uniform vec4 lightDiffuse;"
			"uniform vec4 lightSpecular;"
			"uniform vec4 lightAttenuation;"
			"uniform vec4 lightPosition;"
			""
			"in vec4 fragPosition;"
			"in vec4 fragNormal;"
			""
			"out vec4 color;"
			""
			"void main()"
			"{"
			"	vec4 lightOffset = lightPosition - fragPosition;"
			"	float dist = length(lightOffset);"
			"	float attenuation = 1.0 / (lightAttenuation.y + lightAttenuation.z*dist + lightAttenuation.w*dist*dist);"
			"	vec4 lightOffsetDir = normalize(lightOffset);"
			"	vec4 reflection = reflect(-lightOffsetDir, fragNormal);"
			"	vec4 viewerDir = vec4(-normalize(fragPosition.xyz), 0.0);"
			""
			"	vec4 diffuse = lightDiffuse*surfaceDiffuse * max(dot(lightOffsetDir, fragNormal), 0.0);"
			"	vec4 specular = lightSpecular*surfaceSpecular * pow(max(dot(reflection, viewerDir), 0.0), surfaceShininess);"
			""
			"	color = attenuation * (diffuse + specular);"
			"}";
		ShaderHandle fragmentShaderHandle = Renderer::GetInstance()->MakeShader(move(fragmentShader));

		GraphicsProgram graphicsProgram;
		graphicsProgram.AttachShader(move(vertexShaderHandle));
		graphicsProgram.AttachShader(move(fragmentShaderHandle));
		graphicsProgram.SetSubparameter(Parameter::Wvp, "wvp");
		graphicsProgram.SetSubparameter(Parameter::Wv, "wv");
		graphicsProgram.SetSubparameter(Parameter::InverseTransposeWv, "normalMatrix");
		graphicsProgram.SetSubparameter(Parameter::Surface / Attribute::Diffuse, "surfaceDiffuse");
		graphicsProgram.SetSubparameter(Parameter::Surface / Attribute::SpecularColor, "surfaceSpecular");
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

	Ogre::ColourValue ToOgre(Colora color)
	{
		return Ogre::ColourValue(color.Red, color.Green, color.Blue, color.Alpha);
	}
	
	unordered_map<PhongMaterial, shared_ptr<Ogre::Material>> gMaterials;
	
	shared_ptr<Ogre::Material> GenerateMaterial(const PhongMaterial &phongMaterial)
	{
		string materialName = "Kros_XrUi_Mat_Phong_";
		materialName += to_string(gMaterials.size());
		
		auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

		auto technique0 = mat->getTechnique(0);
		
		const auto emissive = ToOgre(phongMaterial.GetEmissiveColor());
		
		auto pass0 = technique0->getPass(0);
		pass0->setIlluminationStage(Ogre::IS_AMBIENT);
		pass0->setAmbient(ToOgre(phongMaterial.GetAmbientColor()));
		pass0->setEmissive(emissive);
		pass0->setDiffuse(ToOgre(phongMaterial.GetDiffuseColor()));
		pass0->setSpecular(ToOgre(phongMaterial.GetSpecularColor()));
		pass0->setShininess(phongMaterial.GetSpecularShininess());
		pass0->setVertexProgram("PrePhong_v");
		pass0->setFragmentProgram("PrePhong_f");
		
		// TODO: Threshold
		if (emissive.a < 0.9375)
		{
			pass0->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
			pass0->setDepthWriteEnabled(false);
		}
		
		auto pass1 = technique0->createPass();
		pass1->setIlluminationStage(Ogre::IS_PER_LIGHT);
		pass1->setIteratePerLight(true);
		pass1->setSceneBlending(Ogre::SBT_ADD);
		pass1->setAmbient(ToOgre(phongMaterial.GetAmbientColor()));
		pass1->setEmissive(emissive);
		pass1->setDiffuse(ToOgre(phongMaterial.GetDiffuseColor()));
		pass1->setSpecular(ToOgre(phongMaterial.GetSpecularColor()));
		pass1->setShininess(phongMaterial.GetSpecularShininess());
		pass1->setVertexProgram("Phong_v");
		pass1->setFragmentProgram("Phong_f");

		gMaterials.emplace(phongMaterial, mat);
		return mat;
	}
}

ForwardShadingMaterial PhongMaterial::GetForwardShadingMaterial() const
{
	CompositionState prePhongCompositionState;

	if (GetEmissiveColor().Alpha < 0.9375)
		prePhongCompositionState = CompositionState::Transparent;
	else
		prePhongCompositionState = CompositionState::Opaque;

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
				{ Parameter::Surface / Attribute::Emissive, GetEmissiveColor() },
				{ Parameter::Surface / Attribute::Ambient, GetAmbientColor() },
				{ Parameter::Surface / Attribute::Diffuse, GetDiffuseColor() },
				{ Parameter::Surface / Attribute::SpecularColor, GetSpecularColor() },
				{ Parameter::Surface / Attribute::SpecularShininess, GetSpecularShininess() }
			}
		);
}

shared_ptr<Ogre::Material> PhongMaterial::GetOgreMaterial() const
{
	return GetForwardShadingMaterial().GetOgreMaterial();

	if (gMaterials.count(*this))
		return gMaterials.at(*this);
	else
		return GenerateMaterial(*this);
}
