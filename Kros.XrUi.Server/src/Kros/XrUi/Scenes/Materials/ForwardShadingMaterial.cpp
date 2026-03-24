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

#include "ForwardShadingMaterial.hpp"

#include <unordered_map>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include "Kros/XrUi/Scenes/Renderers/detail/OgreClassic/GraphicsProgramImpl.hpp"
#include "Kros/XrUi/Scenes/Renderers/detail/OgreClassic/Interop.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

ForwardShadingMaterial::ForwardShadingMaterial(vector<PassEntry> passes, unordered_map<Subparameter, ShaderArg> arguments) :
	mPasses(move(passes)),
	mArguments(move(arguments))
{
}

ForwardShadingMaterial ForwardShadingMaterial::GetForwardShadingMaterial() const
{
	return *this;
}

namespace
{
	const auto ResourceGroupName = "Kros XR UI - Ogre Classic Renderer Managed";

	unordered_map<ForwardShadingMaterial, shared_ptr<Ogre::Material>> gMaterials;

	Ogre::GpuProgramType ToOgreGpuProgramType(ShaderStage kros)
	{
		switch (kros)
		{
			case ShaderStage::Vertex:
				return Ogre::GpuProgramType::GPT_VERTEX_PROGRAM;
			case ShaderStage::TesselationControl:
				return Ogre::GpuProgramType::GPT_HULL_PROGRAM;
			case ShaderStage::TesselationEvaluation:
				return Ogre::GpuProgramType::GPT_DOMAIN_PROGRAM;
			case ShaderStage::Geometry:
				return Ogre::GpuProgramType::GPT_GEOMETRY_PROGRAM;
			case ShaderStage::Fragment:
				return Ogre::GpuProgramType::GPT_FRAGMENT_PROGRAM;
			case ShaderStage::Compute:
				return Ogre::GpuProgramType::GPT_COMPUTE_PROGRAM;
		}
	}

	void SetGpuProgram(Ogre::Pass* pass, ShaderStage stage, shared_ptr<Ogre::GpuProgram> program)
	{
		pass->setGpuProgram(ToOgreGpuProgramType(stage), move(program), false);
	}

	void SetGpuProgramParams(Ogre::Pass* pass, ShaderStage stage, shared_ptr<Ogre::GpuProgramParameters> params)
	{
		switch (stage)
		{
			case ShaderStage::Vertex:
				return pass->setVertexProgramParameters(move(params));
			case ShaderStage::TesselationControl:
				return pass->setTessellationHullProgramParameters(move(params));
			case ShaderStage::TesselationEvaluation:
				return pass->setTessellationDomainProgramParameters(move(params));
			case ShaderStage::Geometry:
				return pass->setGeometryProgramParameters(move(params));
			case ShaderStage::Fragment:
				return pass->setFragmentProgramParameters(move(params));
			case ShaderStage::Compute:
				return pass->setComputeProgramParameters(move(params));
		}
	}

	struct OgreAutoConstant
	{
		Ogre::GpuProgramParameters::AutoConstantType Type;
		size_t Index;

		constexpr OgreAutoConstant(Ogre::GpuProgramParameters::AutoConstantType type, size_t index) :
			Type(type),
			Index(index)
		{
		}

		constexpr OgreAutoConstant(Ogre::GpuProgramParameters::AutoConstantType type) :
			OgreAutoConstant(type, 0)
		{
		}
	};

	std::optional<OgreAutoConstant> ToOgreAutoConstant(Subparameter subparam, const unordered_map<Attribute, size_t>& textureUnitsViews)
	{
		if (subparam == Parameter::World)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_WORLD_MATRIX;
		else if (subparam == Parameter::View)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_VIEW_MATRIX;
		else if (subparam == Parameter::Projection)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_PROJECTION_MATRIX;
		else if (subparam == Parameter::Wvp)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_WORLDVIEWPROJ_MATRIX;
		else if (subparam == Parameter::Wv)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_WORLDVIEW_MATRIX;
		else if (subparam == Parameter::InverseTransposeWv)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_INVERSE_TRANSPOSE_WORLDVIEW_MATRIX;
		else if (subparam == Parameter::NormalMatrix)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_NORMAL_MATRIX;
		else if (subparam == Parameter::Surface / Attribute::Ambient)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_SURFACE_AMBIENT_COLOUR;
		else if (subparam == Parameter::Surface / Attribute::Diffuse)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_SURFACE_DIFFUSE_COLOUR;
		else if (subparam == Parameter::Surface / Attribute::SpecularColor)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_SURFACE_SPECULAR_COLOUR;
		else if (subparam == Parameter::Surface / Attribute::Emissive)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_SURFACE_EMISSIVE_COLOUR;
		else if (subparam == Parameter::Surface / Attribute::SpecularShininess)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_SURFACE_SHININESS;
		else if (subparam == Parameter::Light / Attribute::Ambient)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_AMBIENT_LIGHT_COLOUR;
		else if (subparam == Parameter::Light / Attribute::Diffuse)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_LIGHT_DIFFUSE_COLOUR;
		else if (subparam == Parameter::Light / Attribute::SpecularColor)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_LIGHT_SPECULAR_COLOUR;
		else if (subparam == Parameter::Light / Attribute::RangeAndAttenuation)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_LIGHT_ATTENUATION;
		else if (subparam == Parameter::Light / Attribute::Position)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_LIGHT_POSITION;
		else if (subparam == Parameter::Light / Attribute::PositionInViewSpace)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_LIGHT_POSITION_VIEW_SPACE;
		else if (subparam == Parameter::Light / Attribute::Direction)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_LIGHT_DIRECTION;
		else if (subparam == Parameter::ViewportSize / Attribute::X)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_VIEWPORT_WIDTH;
		else if (subparam == Parameter::ViewportSize / Attribute::Y)
			return Ogre::GpuProgramParameters::AutoConstantType::ACT_VIEWPORT_HEIGHT;
		else if (subparam.GetRoot() == Parameter::TextureUnitViews)
		{
			const auto& relative = subparam.GetRelative();

			if ((relative.size() == 2) and (relative[1] == Attribute::Transform))
				return OgreAutoConstant { Ogre::GpuProgramParameters::AutoConstantType::ACT_TEXTURE_MATRIX, textureUnitsViews.at(relative[0]) };
			else
				throw logic_error("Invalid texture unit view subparameter.");
		}
		else
			return nullopt;
	}

	void SetParam(Ogre::GpuProgramParameters* params, const string& name, ShaderArg arg)
	{
		if (auto a = get_if<float>(&arg))
			params->setNamedConstant(name, *a);
		else if (auto a = get_if<vec<float, 2>>(&arg))
			params->setNamedConstant(name, ToOgre(*a));
		else if (auto a = get_if<vec<float, 3>>(&arg))
			params->setNamedConstant(name, ToOgre(*a));
		else if (auto a = get_if<vec<float, 4>>(&arg))
			params->setNamedConstant(name, ToOgre(*a));
		else if (auto a = get_if<Colora>(&arg))
			params->setNamedConstant(name, Ogre::Vector4(a->Red, a->Green, a->Blue, a->Alpha));
		else
			throw logic_error("Internal Kros Error: Shader argument type not yet supported.");
	}

	void SetupStage
	(
		Ogre::Pass* pass, const OgreClassic::GraphicsProgramImpl& programImpl,
		const unordered_map<Subparameter, ShaderArg>& args,
		const unordered_map<Attribute, size_t>& textureUnitsViews,
		ShaderStage stage
	)
	{
		if (auto shader = programImpl.GetProgram(stage))
		{
			auto ogreParams = shader->createParameters();
			// TODO: Attribute binding?

			SetGpuProgram(pass, stage, move(shader));

			for (const auto& subparamParam : programImpl.SubparameterParams)
			{
				if (ogreParams->_findNamedConstantDefinition(subparamParam.second))
				{
					const auto& subparam = subparamParam.first;

					if (subparam.GetRoot() == Parameter::TextureUnitViews)
					{
						const auto& relative = subparam.GetRelative();

						if ((relative.size() == 2) and (relative[1] == Attribute::TextureUnit))
						{
							ogreParams->setNamedConstant(subparamParam.second, int(textureUnitsViews.at(relative[0])));
							continue;
						}
					}

					if (args.count(subparam))
						SetParam(ogreParams.get(), subparamParam.second, args.at(subparam));
					else if (const auto ogreAutoConst = ToOgreAutoConstant(subparam, textureUnitsViews))
						ogreParams->setNamedAutoConstant(subparamParam.second, ogreAutoConst->Type, ogreAutoConst->Index);
				}
			}

			SetGpuProgramParams(pass, stage, move(ogreParams));
		}
	}

	Ogre::ColourValue ToOgreColour(const ShaderArg& arg)
	{
		const auto color = get<Colora>(arg);

		return Ogre::ColourValue(color.Red, color.Green, color.Blue, color.Alpha);
	}

	Ogre::CullingMode FromIncludedFacesToOgreCullingMode(PrimitiveFaces kros)
	{
		switch (kros)
		{
			case PrimitiveFaces::None:
				throw logic_error("Internal Kros Error: Culling both faces not yet supported.");
			case PrimitiveFaces::Front:
				return Ogre::CullingMode::CULL_CLOCKWISE;
			case PrimitiveFaces::Back:
				return Ogre::CullingMode::CULL_ANTICLOCKWISE;
			case PrimitiveFaces::Both:
				return Ogre::CullingMode::CULL_NONE;
		}
	}
}

// TODO: Move OGRE Material generation to OgreClassicRenderer.

shared_ptr<Ogre::Material> ForwardShadingMaterial::GetOgreMaterial() const
{
	if (gMaterials.count(*this))
		return gMaterials.at(*this);
	else
		return gMaterials.emplace(*this, GenerateOgreMaterial()).first->second;
}

shared_ptr<Ogre::Material> ForwardShadingMaterial::GenerateOgreMaterial() const
{
	string materialName = "mat_ForwardShading_";
	materialName += to_string(gMaterials.size());

	auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), ResourceGroupName);
	auto technique0 = mat->getTechnique(0);
	technique0->removeAllPasses();

	for (const auto& passEntry : mPasses)
	{
		auto pass = technique0->createPass();

		if (const auto perLights = passEntry.MaxLightCount)
		{
			pass->setIteratePerLight(true);

			// OGRE's Max Simultaneous Lights does not refer to the number of lights passed to the shader.
			//pass->setMaxSimultaneousLights(*perLights);
		}
		else
			pass->setIteratePerLight(false);

		unordered_map<Attribute, size_t> textureUnitViews;

		for (const auto& argBySubparam : mArguments)
		{
			if (argBySubparam.first.GetRoot() == Parameter::TextureUnitViews)
			{
				const auto& relative = argBySubparam.first.GetRelative();

				get<shared_ptr<TextureUnitView>>(argBySubparam.second)->AddOgre(mat, 0, pass->getIndex());

				if (relative.size() > 0)
					textureUnitViews.emplace(relative[0], textureUnitViews.size());
				else
					throw logic_error("Invalid texture unit subparameter.");
			}
		}

		if (mArguments.count(Parameter::Surface / Attribute::Emissive))
			pass->setEmissive(ToOgreColour(mArguments.at(Parameter::Surface / Attribute::Emissive)));
		if (mArguments.count(Parameter::Surface / Attribute::Ambient))
			pass->setAmbient(ToOgreColour(mArguments.at(Parameter::Surface / Attribute::Ambient)));
		if (mArguments.count(Parameter::Surface / Attribute::Diffuse))
			pass->setDiffuse(ToOgreColour(mArguments.at(Parameter::Surface / Attribute::Diffuse)));
		if (mArguments.count(Parameter::Surface / Attribute::SpecularColor))
			pass->setSpecular(ToOgreColour(mArguments.at(Parameter::Surface / Attribute::SpecularColor)));
		if (mArguments.count(Parameter::Surface / Attribute::SpecularShininess))
			pass->setShininess(get<float>(mArguments.at(Parameter::Surface / Attribute::SpecularShininess)));

		if (const auto& graphicsProgram = dynamic_pointer_cast<OgreClassic::GraphicsProgramImpl>(passEntry.Pass.GraphicsProgram.GetImpl()))
		{
			SetupStage(pass, *graphicsProgram, mArguments, textureUnitViews, ShaderStage::Vertex);
			SetupStage(pass, *graphicsProgram, mArguments, textureUnitViews, ShaderStage::TesselationControl);
			SetupStage(pass, *graphicsProgram, mArguments, textureUnitViews, ShaderStage::TesselationEvaluation);
			SetupStage(pass, *graphicsProgram, mArguments, textureUnitViews, ShaderStage::Geometry);
			SetupStage(pass, *graphicsProgram, mArguments, textureUnitViews, ShaderStage::Fragment);
		}
		else
			throw logic_error("Internal Kros Error: Non-OGRE implementations not yet supported.");

		pass->setCullingMode(FromIncludedFacesToOgreCullingMode(passEntry.Pass.PrimitiveFaces));
		passEntry.Pass.CompositionState.WriteToOgre(pass);
	}

	return mat;
}
