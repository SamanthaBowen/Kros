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

#ifndef Kros_XrUi_Scenes_Shaders_GraphicsProgramHandle_hpp
#define Kros_XrUi_Scenes_Shaders_GraphicsProgramHandle_hpp

#include <memory>

namespace Kros::XrUi::Scenes
{
	class Renderer;
	class GraphicsProgramImpl;
	class ForwardShadingMaterial;

	class GraphicsProgramHandle
	{
		friend Renderer;
		friend ForwardShadingMaterial;

		public:
			GraphicsProgramHandle() = default;
			GraphicsProgramHandle(std::nullptr_t);
			GraphicsProgramHandle(std::shared_ptr<GraphicsProgramImpl> impl);

			bool operator ==(const GraphicsProgramHandle& rhs) const;
			bool operator !=(const GraphicsProgramHandle& rhs) const;

			size_t hash_code() const;
		private:
			std::shared_ptr<GraphicsProgramImpl> mImpl;

			const std::shared_ptr<GraphicsProgramImpl>& GetImpl() const;
	};

	class GraphicsProgramImpl
	{
		public:
			virtual ~GraphicsProgramImpl() = default;
	};

	inline GraphicsProgramHandle::GraphicsProgramHandle(std::nullptr_t)
	{
	}

	inline GraphicsProgramHandle::GraphicsProgramHandle(std::shared_ptr<GraphicsProgramImpl> impl) :
		mImpl(std::move(impl))
	{
	}

	inline bool GraphicsProgramHandle::operator ==(const GraphicsProgramHandle& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool GraphicsProgramHandle::operator !=(const GraphicsProgramHandle& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t GraphicsProgramHandle::hash_code() const
	{
		return std::hash<decltype(mImpl)>()(mImpl);
	}

	inline const std::shared_ptr<GraphicsProgramImpl>& GraphicsProgramHandle::GetImpl() const
	{
		return mImpl;
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::GraphicsProgramHandle>
	{
		size_t operator ()(const Kros::XrUi::Scenes::GraphicsProgramHandle &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
