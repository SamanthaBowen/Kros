#include "ArOverlay.hpp"

#include <OgreAxisAlignedBox.h>
#include <OgreHardwareBufferManager.h>
#include <OgreMaterialManager.h>
#include <OgreNode.h>
#include <OgreRoot.h>
#include <OgreTechnique.h>

using namespace std;
using namespace Ogre;
using namespace Unicorn::Sdk::Simulator::detail;

namespace
{
	template <typename T>
	inline T *&Ve(void *&buf)
	{
		return (T*&)(buf);
	}

	void SetupRenderOp(Ogre::RenderOperation &renderOp)
	{
		if (renderOp.vertexData)
		{
			delete renderOp.vertexData;
			renderOp.vertexData = nullptr;
		}

		renderOp.vertexData = new VertexData();

		renderOp.indexData = 0;
		renderOp.vertexData->vertexStart = 0;
		renderOp.operationType = RenderOperation::OT_TRIANGLE_LIST;
		renderOp.useIndexes = false;

		VertexDeclaration *decl = renderOp.vertexData->vertexDeclaration;
		VertexBufferBinding *bind = renderOp.vertexData->vertexBufferBinding;

		size_t offset = 0;
		decl->addElement(0, offset, VET_FLOAT3, VES_POSITION);
		offset += VertexElement::getTypeSize(VET_FLOAT3);
		decl->addElement(0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0);

		renderOp.vertexData->vertexCount = 6;

		HardwareVertexBufferSharedPtr buffer =
			HardwareBufferManager::getSingleton().createVertexBuffer
			(
				decl->getVertexSize(0),
				renderOp.vertexData->vertexCount,
				HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY
			);
		bind->setBinding(0, buffer);

		void *buf = static_cast<void*>(buffer->lock(HardwareBuffer::HBL_DISCARD));

		// Left Top Triangle, Left Top Corner
		*Ve<float>(buf)++ = -1;
		*Ve<float>(buf)++ = 1;
		*Ve<float>(buf)++ = 0;
		*Ve<float>(buf)++ = 0;
		*Ve<float>(buf)++ = 1;

		// Left Top Triangle, Left Bottom Corner
		*Ve<float>(buf)++ = -1;
		*Ve<float>(buf)++ = -1;
		*Ve<float>(buf)++ = 0;
		*Ve<float>(buf)++ = 0;
		*Ve<float>(buf)++ = 0;

		// Left Top Triangle, Right Top Corner
		*Ve<float>(buf)++ = 1;
		*Ve<float>(buf)++ = 1;
		*Ve<float>(buf)++ = 0;
		*Ve<float>(buf)++ = 1;
		*Ve<float>(buf)++ = 1;

		// Right Bottom Triangle, Left Bottom Corner
		*Ve<float>(buf)++ = -1;
		*Ve<float>(buf)++ = -1;
		*Ve<float>(buf)++ = 0;
		*Ve<float>(buf)++ = 0;
		*Ve<float>(buf)++ = 0;

		// Right Bottom Triangle, Right Bottom Corner
		*Ve<float>(buf)++ = 1;
		*Ve<float>(buf)++ = -1;
		*Ve<float>(buf)++ = 0;
		*Ve<float>(buf)++ = 1;
		*Ve<float>(buf)++ = 0;

		// Right Bottom Triangle, Right Top Corner
		*Ve<float>(buf)++ = 1;
		*Ve<float>(buf)++ = 1;
		*Ve<float>(buf)++ = 0;
		*Ve<float>(buf)++ = 1;
		*Ve<float>(buf)++ = 1;

		buffer->unlock();
	}
}

ArOverlay::ArOverlay()
{
	setBoundingBox(Ogre::AxisAlignedBox::EXTENT_INFINITE);
	SetupRenderOp(mRenderOp);
}

void ArOverlay::SetMaterial(const MaterialPtr &material)
{
	setMaterial(material);
}

Ogre::Real ArOverlay::getSquaredViewDepth(const Camera *cam) const
{
	//return mParentNode->getSquaredViewDepth(cam);
	return numeric_limits<Ogre::Real>::infinity();
}

Ogre::Real ArOverlay::getBoundingRadius() const
{
	return numeric_limits<Ogre::Real>::infinity();
}
