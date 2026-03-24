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

#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_VertexBufferImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_VertexBufferImpl_hpp

#include <OgreAxisAlignedBox.h>
#include <OgreHardwareVertexBuffer.h>

#include "Kros/XrUi/Scenes/Elements/StructBuffer.hpp"
#include "Kros/XrUi/Scenes/Meshes/VertexBufferHandle.hpp"

#include "Bounds.hpp"

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	struct VertexBufferImpl :
		public Scenes::VertexBufferImpl
	{
		struct Element
		{
			size_t Offset;
			Ogre::VertexElementType Type;
			Ogre::VertexElementSemantic Semantic;

			inline constexpr Element(size_t offset, Ogre::VertexElementType type, Ogre::VertexElementSemantic semantic) :
				Offset(offset),
				Type(type),
				Semantic(semantic)
			{
			}
		};

		std::shared_ptr<Ogre::HardwareVertexBuffer> Buffer;
		std::vector<Element> Elements;
		std::optional<Bounds> Bounds;

		VertexBufferImpl(StructBuffer vertexBuffer);
	};
}

#endif
