#include "UnlitTextureMaterial.hpp"

#include <unordered_map>
#include <Kros/Utils/hashable_weak_ptr.hpp>
#include <Kros/Utils/Hash/hasher.hpp>

#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Scenes;

namespace
{
	struct Key
	{
		TextureUnit* TextureUnit;
		CompositionState CompositionState;

		constexpr bool operator ==(const Key &rhs) const
		{
			return
				(TextureUnit == rhs.TextureUnit) and
				(CompositionState == rhs.CompositionState);
		}

		constexpr size_t hash_code() const
		{
			return combined_hash(TextureUnit, CompositionState);
		}
	};

	size_t gMaterialIndexNext = 0;
	unordered_map<Key, shared_ptr<Ogre::Material>, Kros::Utils::hasher<Key>> gMaterials;
	unordered_map<TextureUnit*, weak_ptr<TextureUnit>> gTextureUnitsWeak;
	
	void Clean()
	{
		vector<Key> expiredKeys;

		for (const auto &keyMat : gMaterials)
		{
			const auto &key = keyMat.first;

			if (gTextureUnitsWeak.at(key.TextureUnit).expired())
				expiredKeys.push_back(key);

			gTextureUnitsWeak.erase(key.TextureUnit);
		}

		for (const auto key : expiredKeys)
			gMaterials.erase(key);

		gMaterials.reserve(gMaterials.size());
		gTextureUnitsWeak.reserve(gMaterials.size());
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
		const Key key = { material.GetTextureUnit().get(), material.GetCompositionState() };

		Reserve();

		string materialName = "Kros_XrUi_Mat_UnlitTexture_";
		materialName += to_string(gMaterialIndexNext++);
		
		auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

		auto p0 = mat->getTechnique(0)->getPass(0);
		key.TextureUnit->AddOgre(mat, 0, 0);
		key.CompositionState.WriteToOgre(p0);
		p0->setVertexProgram("Textured_v");
		p0->setFragmentProgram("Textured_f");

		gMaterials.emplace(move(key), mat);
		return mat;
	}

	shared_ptr<Ogre::Material> GetMaterial(const UnlitTextureMaterial &material)
	{
		const Key key = { material.GetTextureUnit().get(), material.GetCompositionState() };

		if (gTextureUnitsWeak.count(key.TextureUnit))
		{
			if (gTextureUnitsWeak.at(key.TextureUnit).expired())
			{
				gMaterials.erase(key);
				gTextureUnitsWeak.erase(key.TextureUnit);
			}
			else
				return gMaterials.at(key);
		}

		return GenerateMaterial(material);
	}
}

UnlitTextureMaterial::UnlitTextureMaterial(CompositionState compositionState) :
	UnlitTextureMaterial(make_shared<TextureUnit>(), compositionState)
{
}

UnlitTextureMaterial::UnlitTextureMaterial(std::shared_ptr<TextureUnit> textureUnit, CompositionState compositionState) :
	mTextureUnit(move(textureUnit)),
	mCompositionState(compositionState)
{
}

shared_ptr<TextureUnit> UnlitTextureMaterial::GetTextureUnit() const
{
	return mTextureUnit;
}

CompositionState UnlitTextureMaterial::GetCompositionState() const
{
	return mCompositionState;
}

shared_ptr<Ogre::Material> UnlitTextureMaterial::GetOgreMaterial() const
{
	return GetMaterial(*this);
}
