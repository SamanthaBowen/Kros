#ifndef Kros_XrUi_Scenes_TextureUnitView_hpp
#define Kros_XrUi_Scenes_TextureUnitView_hpp

#include <vector>
#include <Kros/Utils/Hash/hash.hpp>

#include "TextureUnitViewState.hpp"

namespace Ogre
{
	class Material;
	class TextureUnitState;
};

namespace Kros::XrUi::Scenes
{
	class TextureUnitView
	{
		public:
			TextureUnitView();
			TextureUnitView(ImageHandle texture);
			TextureUnitView(ImageHandle texture, SamplerHandle sampler);
			TextureUnitView(TextureUnitViewState state);
			TextureUnitView(TextureUnitState unitState, TextureTransform transform);
			TextureUnitView(ImageHandle texture, SamplerHandle sample, TextureTransform transform);

			TextureUnitViewState GetState() const;
			void SetState(const TextureUnitViewState &state);
			void SetTexture(ImageHandle texture);
			void SetSampler(SamplerHandle sampler);

			Ogre::TextureUnitState* AddOgre(std::shared_ptr<Ogre::Material> material, size_t technique, size_t pass);
		private:
			TextureUnitViewState mState;
			std::vector<std::shared_ptr<Ogre::TextureUnitState>> mOgres;

			void UpdateOgre(Ogre::TextureUnitState* ogre);
	};

	inline TextureUnitView::TextureUnitView(ImageHandle texture, SamplerHandle sample, TextureTransform transform) :
		TextureUnitView(TextureUnitState { std::move(texture), std::move(sample) }, std::move(transform))
	{
	}

	inline TextureUnitView::TextureUnitView(ImageHandle texture, SamplerHandle sampler) :
		TextureUnitView()
	{
		SetTexture(std::move(texture));
		SetSampler(std::move(sampler));
	}

	inline TextureUnitView::TextureUnitView(ImageHandle texture) :
		TextureUnitView()
	{
		SetTexture(std::move(texture));
	}

	inline void TextureUnitView::SetTexture(ImageHandle texture)
	{
		auto state = GetState();
		state.TextureUnit.Texture = std::move(texture);
		SetState(state);
	}

	inline void TextureUnitView::SetSampler(SamplerHandle sampler)
	{
		auto state = GetState();
		state.TextureUnit.Sampler = std::move(sampler);
		SetState(state);
	}
}

#endif
