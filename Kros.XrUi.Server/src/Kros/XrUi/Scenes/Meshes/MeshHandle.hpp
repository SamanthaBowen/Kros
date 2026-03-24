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

#ifndef Kros_XrUi_Scenes_Meshes_MeshHandle_hpp
#define Kros_XrUi_Scenes_Meshes_MeshHandle_hpp

#include <memory>

#include "Mesh.hpp"

namespace Ogre
{
	class Mesh;
}

namespace Kros::XrUi::Scenes
{
	class MeshInstance;
	class MeshImpl;
	class DynamicMeshHandle;

	class MeshHandle
	{
		friend MeshInstance;
		friend DynamicMeshHandle;

		public:
			MeshHandle() = default;
			MeshHandle(std::nullptr_t other);
			MeshHandle(std::shared_ptr<MeshImpl> impl);

			explicit operator bool() const;
			MeshHandle& operator =(std::nullptr_t rhs);

			size_t hash_code() const;
		protected:
			void assign(std::nullptr_t rhs);
		private:
			std::shared_ptr<MeshImpl> mImpl;
	};

	class DynamicMeshHandle :
		public MeshHandle
	{
		public:
			DynamicMeshHandle() = default;
			DynamicMeshHandle(std::nullptr_t other);
			explicit DynamicMeshHandle(std::shared_ptr<MeshImpl> impl);

			DynamicMeshHandle& operator =(std::nullptr_t rhs);

			void Set(Mesh value);
	};

	class MeshImpl
	{
		public:
			virtual ~MeshImpl() = default;

			virtual bool GetIsDynamic() = 0;
			virtual void Set(Mesh value) = 0;
	};

	inline MeshHandle::MeshHandle(std::nullptr_t other) :
		MeshHandle()
	{
	}

	inline DynamicMeshHandle::DynamicMeshHandle(std::nullptr_t other) :
		MeshHandle()
	{
	}

	inline MeshHandle& MeshHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}

	inline DynamicMeshHandle& DynamicMeshHandle::operator =(std::nullptr_t rhs)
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
