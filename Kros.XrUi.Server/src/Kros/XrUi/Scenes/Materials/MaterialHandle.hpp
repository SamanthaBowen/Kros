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

#ifndef Kros_XrUi_Scenes_MaterialHandle_hpp
#define Kros_XrUi_Scenes_MaterialHandle_hpp

#include <memory>

namespace Kros::XrUi::Scenes
{
	class MaterialImpl;
	class Renderer;
	class MeshInstance;
	class SubmeshInstance;

	class MaterialHandle
	{
		friend Renderer;
		friend MeshInstance;
		friend SubmeshInstance;

		public:
			MaterialHandle() = default;
			MaterialHandle(std::nullptr_t);
			MaterialHandle(std::shared_ptr<MaterialImpl> impl);

			explicit operator bool() const;
			bool operator ==(const MaterialHandle& rhs) const;
			bool operator !=(const MaterialHandle& rhs) const;

			size_t hash_code() const;
		private:
			std::shared_ptr<MaterialImpl> mImpl;

			const std::shared_ptr<MaterialImpl>& GetImpl() const;
	};

	class MaterialImpl
	{
		public:
			virtual ~MaterialImpl() = default;
	};

	inline MaterialHandle::MaterialHandle(std::nullptr_t)
	{
	}

	inline MaterialHandle::MaterialHandle(std::shared_ptr<MaterialImpl> impl) :
		mImpl(std::move(impl))
	{
	}

	inline MaterialHandle::operator bool() const
	{
		return bool(mImpl);
	}

	inline bool MaterialHandle::operator ==(const MaterialHandle& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool MaterialHandle::operator !=(const MaterialHandle& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t MaterialHandle::hash_code() const
	{
		return std::hash<decltype(mImpl)>()(mImpl);
	}

	inline const std::shared_ptr<MaterialImpl>& MaterialHandle::GetImpl() const
	{
		return mImpl;
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::MaterialHandle>
	{
		size_t operator ()(const Kros::XrUi::Scenes::MaterialHandle &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
