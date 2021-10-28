#ifndef Kros_XrUi_Scenes_Meshes_MeshHandle_hpp
#define Kros_XrUi_Scenes_Meshes_MeshHandle_hpp

#include <memory>

namespace Ogre
{
	class Mesh;
}

namespace Kros::XrUi::Scenes
{
	class MeshInstance;

	class MeshHandle
	{
		friend MeshInstance;

		public:
			MeshHandle() = default;
			MeshHandle(std::nullptr_t other);
			MeshHandle(std::shared_ptr<Ogre::Mesh> ogre);

			explicit operator bool() const;
			MeshHandle& operator =(std::nullptr_t rhs);

			size_t hash_code() const;
		private:
			std::shared_ptr<Ogre::Mesh> mOgre;

			void assign(std::nullptr_t rhs);

			std::shared_ptr<Ogre::Mesh> GetOgre() const &;
			std::shared_ptr<Ogre::Mesh> GetOgre() &&;
	};

	inline MeshHandle::MeshHandle(std::nullptr_t other) :
		MeshHandle()
	{
	}

	inline MeshHandle& MeshHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::MeshHandle>
	{
		size_t operator ()(const Kros::XrUi::Scenes::MeshHandle &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
