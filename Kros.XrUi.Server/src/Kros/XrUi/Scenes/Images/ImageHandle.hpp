#ifndef Kros_XrUi_Scenes_ImageHandle_hpp
#define Kros_XrUi_Scenes_ImageHandle_hpp

#include <memory>
#include "Image.hpp"

namespace Ogre
{
	class Texture;
}

namespace Kros::XrUi
{
	class Compositor;
}

namespace Kros::XrUi::Scenes
{
	class DynamicImageHandle;
	class TextureUnitView;
	class Renderer;

	class ImageHandle
	{
		friend DynamicImageHandle;
		friend TextureUnitView;
		friend Renderer;

		friend Compositor;

		public:
			ImageHandle() = default;
			ImageHandle(std::nullptr_t other);
			ImageHandle(std::shared_ptr<Ogre::Texture> ogre);

			explicit operator bool() const;
			ImageHandle& operator =(std::nullptr_t rhs);

			size_t hash_code() const;

			ImageFormat GetFormat() const;
		protected:
			void assign(std::nullptr_t rhs);
		private:
			std::shared_ptr<Ogre::Texture> mOgre;

			std::shared_ptr<Ogre::Texture> GetOgre() const &;
			std::shared_ptr<Ogre::Texture> GetOgre() &&;
	};

	class DynamicImageHandle :
		public ImageHandle
	{
		public:
			DynamicImageHandle() = default;
			DynamicImageHandle(std::nullptr_t other);
			explicit DynamicImageHandle(std::shared_ptr<Ogre::Texture> ogre);

			DynamicImageHandle& operator =(std::nullptr_t rhs);

			void Set(Image value);
	};

	inline ImageHandle::ImageHandle(std::nullptr_t other) :
		ImageHandle()
	{
	}

	inline DynamicImageHandle::DynamicImageHandle(std::nullptr_t other) :
		DynamicImageHandle()
	{
	}

	inline ImageHandle& ImageHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}

	inline DynamicImageHandle& DynamicImageHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}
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
