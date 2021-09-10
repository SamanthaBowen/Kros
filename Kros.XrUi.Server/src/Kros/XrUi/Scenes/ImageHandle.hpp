#ifndef Kros_XrUi_Scenes_ImageHandle_hpp
#define Kros_XrUi_Scenes_ImageHandle_hpp

#include <memory>

namespace Ogre
{
	class Texture;
}

namespace Kros::XrUi::Scenes
{
	class ImageHandle
	{
		public:
			ImageHandle() = default;
			ImageHandle(std::shared_ptr<Ogre::Texture> ogre);

			size_t hash_code() const;

			std::shared_ptr<Ogre::Texture> GetOgreTexture() const &;
			std::shared_ptr<Ogre::Texture> GetOgreTexture() &&;
		private:
			std::shared_ptr<Ogre::Texture> mOgre;
	};
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::ImageHandle>
	{
		size_t operator ()(const Kros::XrUi::Scenes::ImageHandle &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
