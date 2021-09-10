#ifndef Kros_XrUi_Scenes_TextureUnit_hpp
#define Kros_XrUi_Scenes_TextureUnit_hpp

#include <vector>

#include "TextureUnitState.hpp"

namespace Ogre
{
	class Material;
	class TextureUnitState;
};

namespace Kros::XrUi::Scenes
{
	class TextureUnit
	{
		public:
			TextureUnit();

			TextureUnitState GetState() const;
			void SetState(const TextureUnitState &state);
			Ogre::TextureUnitState* AddOgre(std::shared_ptr<Ogre::Material> material, size_t technique, size_t pass);
		private:
			TextureUnitState mState;
			std::vector<std::shared_ptr<Ogre::TextureUnitState>> mOgres;

			void UpdateOgre(Ogre::TextureUnitState* ogre);
	};
}

#endif
