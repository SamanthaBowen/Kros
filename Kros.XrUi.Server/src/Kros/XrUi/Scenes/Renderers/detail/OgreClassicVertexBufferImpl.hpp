#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassicVertexBufferImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassicVertexBufferImpl_hpp

#include <OgreAxisAlignedBox.h>
#include <OgreHardwareVertexBuffer.h>

#include "Kros/XrUi/Scenes/Elements/StructBuffer.hpp"
#include "Kros/XrUi/Scenes/Meshes/VertexBufferHandle.hpp"

#include "OgreClassicBounds.hpp"

namespace Kros::XrUi::Scenes::detail
{
	struct OgreClassicVertexBufferImpl :
		public VertexBufferImpl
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
		std::optional<OgreClassicBounds> Bounds;

		OgreClassicVertexBufferImpl(StructBuffer vertexBuffer);
	};
}

#endif
