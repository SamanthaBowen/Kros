#ifndef Kros_XrUi_Scenes_TextureUnitView_hpp
#define Kros_XrUi_Scenes_TextureUnitView_hpp

#include <vector>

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

			TextureUnitViewState GetState() const;
			void SetState(const TextureUnitViewState &state);
			Ogre::TextureUnitState* AddOgre(std::shared_ptr<Ogre::Material> material, size_t technique, size_t pass);
		private:
			TextureUnitViewState mState;
			std::vector<std::shared_ptr<Ogre::TextureUnitState>> mOgres;

			void UpdateOgre(Ogre::TextureUnitState* ogre);
	};
}

#endif
