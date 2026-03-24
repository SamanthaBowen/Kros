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

#ifndef Kros_XrUi_Scenes_Topologies_TopologyHandle_hpp
#define Kros_XrUi_Scenes_Topologies_TopologyHandle_hpp

#include <memory>

#include "Kros/XrUi/Scenes/Elements/ElementFormat.hpp"

namespace Kros::XrUi::Scenes
{
	class Renderer;

	class TopologyHandle
	{
		friend Scenes::Renderer;

		public:
			TopologyHandle() = default;
			TopologyHandle(std::nullptr_t other);

			explicit operator bool() const;
			TopologyHandle& operator =(std::nullptr_t rhs);

			size_t hash_code() const;
		private:
			std::shared_ptr<void> mImpl;

			TopologyHandle(std::shared_ptr<void> impl);

			void assign(std::nullptr_t rhs);
	};

	inline TopologyHandle::TopologyHandle(std::nullptr_t other) :
		TopologyHandle()
	{
	}

	inline TopologyHandle& TopologyHandle::operator =(std::nullptr_t rhs)
	{
		assign(rhs);
		return *this;
	}
}

#endif
