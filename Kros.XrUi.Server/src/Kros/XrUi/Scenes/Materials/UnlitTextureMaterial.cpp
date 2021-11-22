#include "UnlitTextureMaterial.hpp"

#include <unordered_map>
#include <Kros/Utils/hashable_weak_ptr.hpp>
#include <Kros/Utils/Hash/hasher.hpp>

#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Shaders/GlslShader.hpp"
#include "Kros/XrUi/Scenes/Shaders/GraphicsProgram.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Scenes;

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
			""
			"in vec2 tex0uv;"
			""
			"out vec4 color;"

			"void main()"
			"{"
				"color = texture(tex0, tex0uv).rgba;"
			"}";
		ShaderHandle fragmentShaderHandle = Renderer::GetInstance()->MakeShader(move(fragmentShader));

		GraphicsProgram graphicsProgram;
		graphicsProgram.AttachShader(move(vertexShaderHandle));
		graphicsProgram.AttachShader(move(fragmentShaderHandle));
		graphicsProgram.SetSubparameter(Parameter::Wvp, "wvp");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Color / Attribute::TextureUnit, "tex0");
		graphicsProgram.SetSubparameter(Parameter::TextureUnitViews / Attribute::Color / Attribute::Transform, "tex0mat");

		return Renderer::GetInstance()->MakeGraphicsProgram(move(graphicsProgram));
	}

	GraphicsProgramHandle GetGraphicsProgram()
	{
		static const auto sResult = GenerateGraphicsProgram();

		return sResult;
	}

	struct Key
	{
		TextureUnitView* TextureUnitView;
		CompositionState CompositionState;

		constexpr bool operator ==(const Key &rhs) const
		{
			return
				(TextureUnitView == rhs.TextureUnitView) and
				(CompositionState == rhs.CompositionState);
		}

		constexpr size_t hash_code() const
		{
			return combined_hash(TextureUnitView, CompositionState);
		}
	};

	size_t gMaterialIndexNext = 0;
	unordered_map<Key, shared_ptr<Ogre::Material>, Kros::Utils::hasher<Key>> gMaterials;
	unordered_map<TextureUnitView*, weak_ptr<TextureUnitView>> gTextureUnitViewsWeak;
	
	void Clean()
	{
		vector<Key> expiredKeys;

		for (const auto &keyMat : gMaterials)
		{
			const auto &key = keyMat.first;

			if (gTextureUnitViewsWeak.at(key.TextureUnitView).expired())
			{
				expiredKeys.push_back(key);
				gTextureUnitViewsWeak.erase(key.TextureUnitView);
			}
		}

		for (const auto key : expiredKeys)
			gMaterials.erase(key);

		gMaterials.reserve(gMaterials.size());
		gTextureUnitViewsWeak.reserve(gMaterials.size());
	}

	bool GetIfRehashWouldOccur()
	{
		return (gMaterials.size() + 1) > (gMaterials.max_load_factor() * gMaterials.bucket_count());
	}

	void Reserve()
	{
		if (GetIfRehashWouldOccur())
			Clean();
	}

	shared_ptr<Ogre::Material> GenerateMaterial(const UnlitTextureMaterial &material)
	{
		const Key key = { material.GetTextureUnitView().get(), material.GetCompositionState() };

		Reserve();

		string materialName = "Kros_XrUi_Mat_UnlitTexture_";
		materialName += to_string(gMaterialIndexNext++);
		
		auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

		auto p0 = mat->getTechnique(0)->getPass(0);
		key.TextureUnitView->AddOgre(mat, 0, 0);
		key.CompositionState.WriteToOgre(p0);
		p0->setVertexProgram("Textured_v");
		p0->setFragmentProgram("Textured_f");

		gTextureUnitViewsWeak.emplace(key.TextureUnitView, material.GetTextureUnitView());
		gMaterials.emplace(move(key), mat);
		return mat;
	}

	shared_ptr<Ogre::Material> GetMaterial(const UnlitTextureMaterial &material)
	{
		const Key key = { material.GetTextureUnitView().get(), material.GetCompositionState() };

		if (gTextureUnitViewsWeak.count(key.TextureUnitView))
		{
			if (gTextureUnitViewsWeak.at(key.TextureUnitView).expired())
			{
				gMaterials.erase(key);
				gTextureUnitViewsWeak.erase(key.TextureUnitView);
			}
			else
				return gMaterials.at(key);
		}

		return GenerateMaterial(material);
	}
}

UnlitTextureMaterial::UnlitTextureMaterial(CompositionState compositionState) :
	UnlitTextureMaterial(make_shared<TextureUnitView>(), compositionState)
{
}

UnlitTextureMaterial::UnlitTextureMaterial(ImageHandle texture, CompositionState compositionState) :
	UnlitTextureMaterial(make_shared<TextureUnitView>(move(texture)), compositionState)
{
}

UnlitTextureMaterial::UnlitTextureMaterial(std::shared_ptr<TextureUnitView> textureUnitView, CompositionState compositionState) :
	mTextureUnitView(move(textureUnitView)),
	mCompositionState(compositionState)
{
}

shared_ptr<TextureUnitView> UnlitTextureMaterial::GetTextureUnitView() const
{
	return mTextureUnitView;
}

CompositionState UnlitTextureMaterial::GetCompositionState() const
{
	return mCompositionState;
}

ForwardShadingMaterial UnlitTextureMaterial::GetForwardShadingMaterial() const
{
	return
		ForwardShadingMaterial
		(
			{
				ForwardShadingMaterial::PassEntry
				{
					Pass { GetGraphicsProgram(), GetCompositionState() }
				}
			},
			{
				{ Parameter::TextureUnitViews / Attribute::Color, GetTextureUnitView() }
			}
		);
}

shared_ptr<Ogre::Material> UnlitTextureMaterial::GetOgreMaterial() const
{
	return GetForwardShadingMaterial().GetOgreMaterial();

	return GetMaterial(*this);
}
