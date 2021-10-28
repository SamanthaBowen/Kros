#include "VoxelGrid.hpp"

#include <OgreHardwareBufferManager.h>
#include <OgreNode.h>

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi::Scenes;
using namespace Kros::Sdk::Simulator::detail;

VoxelGrid::VoxelGrid(shared_ptr<const grid3d<size_t>> grid, size_t pallete) :
	mGrid(move(grid)),
	mPallete(pallete),
	mRenderOpInvalidated(true)
{
	setBoundingBox(Ogre::AxisAlignedBox(Ogre::Vector3(-0.5, -0.5, -0.5), Ogre::Vector3(0.5, 0.5, 0.5)));
}

void VoxelGrid::SetMaterial(poly_any<Material> material)
{
	mMaterial = move(material)->GetOgreMaterial();
}

void VoxelGrid::UpdateGrid()
{
	mRenderOpInvalidated = true;
}

void VoxelGrid::getRenderOperation(Ogre::RenderOperation& op)
{
	if (mRenderOpInvalidated)
		UpdateRenderOp();

	op = mRenderOp;
}

Ogre::Real VoxelGrid::getSquaredViewDepth(const Ogre::Camera *cam) const
{
	return getParentNode()->getSquaredViewDepth(cam);
}

Ogre::Real VoxelGrid::getBoundingRadius() const
{
	auto box = getBoundingBox();
	const auto &mn = box.getMinimum();
	const auto &mx = box.getMaximum();

	Ogre::Real x = max(abs(mn.x), abs(mx.x));
	Ogre::Real y = max(abs(mn.y), abs(mx.y));
	Ogre::Real z = max(abs(mn.z), abs(mx.z));

	return Ogre::Vector3(x, y, z).length();
}

bool VoxelGrid::GetIsVoxelOpaque(ssize_t x, ssize_t y, ssize_t z)
{
	// This function is safe to use with indexes that could be outside the grid.

	if (x < 0 or y < 0 or z < 0)
		return false;
	else
	{
		const auto gridSize = mGrid->size();

		if (X(gridSize) <= x or Y(gridSize) <= y or Z(gridSize) <= z)
			return false;
		else
			return (*mGrid)[{ size_t(x), size_t(y), size_t(z) }] != 0;
	}
}

namespace
{
	template <typename T>
	inline T *&Ve(void *&buf)
	{
		return (T*&)(buf);
	}

	void WriteVoxelFace
	(
		void *&next,
		const vec<Ogre::Real, 3> &corner0,
		const vec<Ogre::Real, 3> &corner1,
		const vec<Ogre::Real, 3> &corner2,
		const vec<Ogre::Real, 3> &corner3
	)
	{
		// First Triangle
		*Ve<float>(next)++ = X(corner0);
		*Ve<float>(next)++ = Y(corner0);
		*Ve<float>(next)++ = Z(corner0);
		*Ve<float>(next)++ = X(corner1);
		*Ve<float>(next)++ = Y(corner1);
		*Ve<float>(next)++ = Z(corner1);
		*Ve<float>(next)++ = X(corner2);
		*Ve<float>(next)++ = Y(corner2);
		*Ve<float>(next)++ = Z(corner2);

		// Second Triangle
		*Ve<float>(next)++ = X(corner2);
		*Ve<float>(next)++ = Y(corner2);
		*Ve<float>(next)++ = Z(corner2);
		*Ve<float>(next)++ = X(corner3);
		*Ve<float>(next)++ = Y(corner3);
		*Ve<float>(next)++ = Z(corner3);
		*Ve<float>(next)++ = X(corner0);
		*Ve<float>(next)++ = Y(corner0);
		*Ve<float>(next)++ = Z(corner0);
	}
}

#include <iostream>

void VoxelGrid::UpdateRenderOp()
{
	delete mRenderOp.vertexData;
	mRenderOp.vertexData = new Ogre::VertexData();
	delete mRenderOp.indexData;
	mRenderOp.indexData = nullptr;
	mRenderOp.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
	mRenderOp.useIndexes = false;

	Ogre::VertexDeclaration *decl = mRenderOp.vertexData->vertexDeclaration;
	Ogre::VertexBufferBinding *bind = mRenderOp.vertexData->vertexBufferBinding;

	size_t offset = 0;
	decl->addElement(0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION);
	offset += Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT3);

	const auto &grid = *mGrid;
	const auto gridSize = grid.size();

	size_t voxelFaceCount = 0;

	//cout << "{ " << X(gridSize) << ", " << Y(gridSize) << ", " << Z(gridSize) << " }" << endl;

	for (size_t k = 0; k < Z(gridSize); ++k)
	{
		for (size_t j = 0; j < Y(gridSize); ++j)
		{
			for (size_t i = 0; i < X(gridSize); ++i)
			{
				//cout << "{ " << i << ", " << j << ", " << k << " }" << endl;
				//cout << "[] = " << grid[{ i, j, k }] << endl;

				if (grid[{ i, j, k }] == mPallete)
				{
					if (!GetIsVoxelOpaque(i - 1, j, k))
						++voxelFaceCount;
					if (!GetIsVoxelOpaque(i + 1, j, k))
						++voxelFaceCount;
					if (!GetIsVoxelOpaque(i, j - 1, k))
						++voxelFaceCount;
					if (!GetIsVoxelOpaque(i, j + 1, k))
						++voxelFaceCount;
					if (!GetIsVoxelOpaque(i, j, k - 1))
						++voxelFaceCount;
					if (!GetIsVoxelOpaque(i, j, k + 1))
						++voxelFaceCount;
				}
			}
		}
	}

	// TODO: Make this more efficent and reuse vertexes.
	mRenderOp.vertexData->vertexCount = 6 * voxelFaceCount;

	Ogre::HardwareVertexBufferSharedPtr buffer =
		Ogre::HardwareBufferManager::getSingleton().createVertexBuffer
		(
			decl->getVertexSize(0),
			mRenderOp.vertexData->vertexCount,
			Ogre::HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY
		);
	bind->setBinding(0, buffer);

	if (voxelFaceCount <= 0)
		return;

	void *next = static_cast<void*>(buffer->lock(Ogre::HardwareBuffer::HBL_DISCARD));

	const Ogre::Real voxelWidth = 1.0/X(gridSize);
	const Ogre::Real voxelHeight = 1.0/Y(gridSize);
	const Ogre::Real voxelDepth = 1.0/Z(gridSize);

	Ogre::Real z = -0.5;

	for (size_t k = 0; k < Z(gridSize); ++k)
	{
		Ogre::Real y = -0.5;

		for (size_t j = 0; j < Y(gridSize); ++j)
		{
			Ogre::Real x = -0.5;

			for (size_t i = 0; i < X(gridSize); ++i)
			{
				if (grid[{ i, j, k }] == mPallete)
				{
					// X- Face
					if (!GetIsVoxelOpaque(i - 1, j, k))
					{
						WriteVoxelFace
						(
							next,
							{ x, y, z },
							{ x, y, z + voxelDepth },
							{ x, y + voxelHeight, z + voxelDepth },
							{ x, y + voxelHeight, z }
						);
					}

					// X+ Face
					if (!GetIsVoxelOpaque(i + 1, j, k))
					{
						WriteVoxelFace
						(
							next,
							{ x + voxelWidth, y, z },
							{ x + voxelWidth, y + voxelHeight, z },
							{ x + voxelWidth, y + voxelHeight, z + voxelDepth },
							{ x + voxelWidth, y, z + voxelDepth }
						);
					}

					// Y- Face
					if (!GetIsVoxelOpaque(i, j - 1, k))
					{
						WriteVoxelFace
						(
							next, 
							{ x, y, z },
							{ x + voxelWidth, y, z },
							{ x + voxelWidth, y, z + voxelDepth },
							{ x, y, z + voxelDepth }
						);
					}

					// Y+ Face
					if (!GetIsVoxelOpaque(i, j + 1, k))
					{
						WriteVoxelFace
						(
							next, 
							{ x, y + voxelHeight, z },
							{ x, y + voxelHeight, z + voxelDepth },
							{ x + voxelWidth, y + voxelHeight, z + voxelDepth },
							{ x + voxelWidth, y + voxelHeight, z }
						);
					}

					// Z- Face
					if (!GetIsVoxelOpaque(i, j, k - 1))
					{
						WriteVoxelFace
						(
							next,
							{ x, y, z },
							{ x, y + voxelHeight, z },
							{ x + voxelWidth, y + voxelHeight, z },
							{ x + voxelWidth, y, z }
						);
					}

					// Z+ Face
					if (!GetIsVoxelOpaque(i, j, k + 1))
					{
						WriteVoxelFace
						(
							next,
							{ x, y, z + voxelDepth },
							{ x + voxelWidth, y, z + voxelDepth },
							{ x + voxelWidth, y + voxelHeight, z + voxelDepth },
							{ x, y + voxelHeight, z + voxelDepth }
						);
					}
				}

				x += voxelWidth;
			}

			y += voxelHeight;
		}

		z += voxelDepth;
	}

	buffer->unlock();
}
