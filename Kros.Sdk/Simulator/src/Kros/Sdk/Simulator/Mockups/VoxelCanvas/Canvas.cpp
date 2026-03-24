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

#include "Canvas.hpp"

#include <cmath>

#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include <Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp>
#include <Kros/XrUi/Scenes/Materials/PhongMaterial.hpp>
#include <Kros/XrUi/Scenes/Renderers/Renderer.hpp>
#include <Kros/XrUi/Scenes/Meshes/Topologies/VertexIndex.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;
using namespace Kros::Utils::Geometry;

using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Scenes;

using namespace Kros::Sdk::Simulator::Mockups::VoxelCanvas;

/*
	TODO: This is probably a problem generally, but it's most noticable with Canvas that the lighting seems to be backwards,
	where surfaces are lit better from the back than the front.

	Fix this.
*/

Canvas::GrabInfo::GrabInfo(boost::signals2::connection movedConnection) :
	MovedConnection(move(movedConnection))
{
}

Canvas::Canvas(shared_ptr<Source<size_t>> materialIndexSource, const vector<poly_any<Material>>& materials) :
	Canvas(move(materialIndexSource), { 16, 16, 16 }, materials)
{
	auto &grid = *mGrid;

	/*
	grid[{ 0, 0, 0 }] = 1;
	grid[{ 1, 0, 0 }] = 2;
	grid[{ 2, 0, 0 }] = 3;
	grid[{ 3, 0, 0 }] = 4;

	grid[{ 0, 1, 0 }] = 5;
	grid[{ 1, 1, 0 }] = 6;
	grid[{ 2, 1, 0 }] = 7;
	grid[{ 3, 1, 0 }] = 8;

	grid[{ 0, 2, 0 }] = 9;
	grid[{ 1, 2, 0 }] = 10;
	grid[{ 2, 2, 0 }] = 11;
	grid[{ 3, 2, 0 }] = 12;
	*/
}

Canvas::Canvas(shared_ptr<Source<size_t>> materialIndexSource, vec<size_t, 3> gridSize, const vector<poly_any<Material>>& materials) :
	mMaterialIndexSource(move(materialIndexSource)),
	mGrid(make_shared<grid3d<size_t>>(gridSize, 0)),
	mMesh(Renderer::GetInstance()->MakeDynamicMesh())
{
	for (const auto &material : materials)
		AddMaterial(material);

	SetPreferredSize(20*cm, 20*cm, 20*cm);
}

Canvas::~Canvas()
{
}

size_t Canvas::AddMaterial(poly_any<Material> material)
{
	const auto index = mPalleteMaterials.size();
	mPalleteMaterials.push_back(Renderer::GetInstance()->MakeMaterial(move(material)));
	UpdateMesh();

	return index + 1;
}

bool Canvas::GetGrabTargetableImpl() const
{
	return true;
}

void Canvas::HandleSizeChanged(const vec<Length, 3> &oldSize, const vec<Length, 3> &newSize)
{
	UpdateMeshScale();
}

void Canvas::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	mGrabInfos.emplace
	(
		grab,
		GrabInfo
		(
			grab->AddInfoChangedHandler
			(
				GetSpace(),
				bind(&Canvas::HandleGrabStartedOrMoved, this, grab.get())
			)
		)
	);
	HandleGrabStartedOrMoved(grab.get());
}

void Canvas::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	mGrabInfos.erase(grab);
}

void Canvas::HandleGrabStartedOrMoved(Grab *grab)
{
	auto &grid = *mGrid;

	const auto lengthPos = grab->GetPoseRelativeTo(GetSpace()).value().Position;
	const auto lengthSize = GetSize();
	const auto size = grid.size();

	vec<ssize_t, 3> index;
	X(index) = round((X(lengthPos) / X(lengthSize) + 0.5) * X(size));
	Y(index) = round((Y(lengthPos) / Y(lengthSize) + 0.5) * Y(size));
	Z(index) = round((Z(lengthPos) / Z(lengthSize) + 0.5) * Z(size));

	if
	(
		(0 <= X(index) and X(index) < X(size)) and
		(0 <= Y(index) and Y(index) < Y(size)) and
		(0 <= Z(index) and Z(index) < Z(size))
	)
	{
		const auto newPalleteIndex = mMaterialIndexSource->GetValue();
		const auto oldPalleteIndex = exchange(grid.at(index), newPalleteIndex);

		if (oldPalleteIndex != newPalleteIndex)
			UpdateMesh();
	}
}

void Canvas::UpdateMeshScale()
{
	if (mMeshInstance)
		mMeshInstance->SetScale(GetSize());
}

bool Canvas::GetIsVoxelOpaque(ssize_t x, ssize_t y, ssize_t z)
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
			return mGrid->at(x, y, z) != 0;
	}
}

namespace
{
	struct Vertex
	{
		vec<float, 3> Position;
	};
}

template <>
class StructTraits<Vertex>
{
	public:
		inline static const array<StructFormatField, 1> Fields
		{
			StructFormatField(Attribute::Position, &Vertex::Position)
		};
};

void Canvas::UpdateMesh()
{
	mMeshInstance = nullptr;

	const auto& grid = *mGrid;
	const auto gridSize = grid.size();
	vector<size_t> faceCounts(mPalleteMaterials.size());

	for (size_t k = 0; k < Z(gridSize); ++k)
	{
		for (size_t j = 0; j < Y(gridSize); ++j)
		{
			for (size_t i = 0; i < X(gridSize); ++i)
			{
				size_t palleteIndex = grid[{ i, j, k }];

				if (palleteIndex != 0)
				{
					size_t submeshIndex = palleteIndex - 1;

					if (!GetIsVoxelOpaque(i - 1, j, k))
						++faceCounts.at(submeshIndex);
					if (!GetIsVoxelOpaque(i + 1, j, k))
						++faceCounts.at(submeshIndex);
					if (!GetIsVoxelOpaque(i, j - 1, k))
						++faceCounts.at(submeshIndex);
					if (!GetIsVoxelOpaque(i, j + 1, k))
						++faceCounts.at(submeshIndex);
					if (!GetIsVoxelOpaque(i, j, k - 1))
						++faceCounts.at(submeshIndex);
					if (!GetIsVoxelOpaque(i, j, k + 1))
						++faceCounts.at(submeshIndex);
				}
			}
		}
	}

	Mesh mesh;
	mesh.Submeshes.reserve(mPalleteMaterials.size());
	const vec<float, 3> voxelSize = { 1.0f / X(gridSize), 1.0f / Y(gridSize), 1.0f / Z(gridSize) };

	for (size_t submeshIndex = 0; submeshIndex < mPalleteMaterials.size(); ++submeshIndex)
	{
		const auto faceCount = faceCounts[submeshIndex];

		// TOOD: Optimize by sharing face corners in vertex buffer.
		StructBuffer vertexBuffer = StructBuffer(ElementTraits<Vertex>::GetFormat(), 4 * faceCount);
		StructBuffer pointBuffer = StructBuffer(ElementTraits<VertexIndex32>::GetFormat(), 2 * 3 * faceCount);

		const auto vertexBufferView = vertexBuffer.GetView<Vertex>();
		const auto pointBufferView = pointBuffer.GetView<VertexIndex32>();

		size_t faceIndex = 0;
		float z = -0.5;

		for (size_t k = 0; k < Z(gridSize); ++k)
		{
			float y = -0.5;

			for (size_t j = 0; j < Y(gridSize); ++j)
			{
				float x = -0.5;

				for (size_t i = 0; i < X(gridSize); ++i)
				{
					if (grid[{ i, j, k }] == submeshIndex + 1)
					{
						if (!GetIsVoxelOpaque(i - 1, j, k))
						{
							const size_t firstVertexIndex = 4 * faceIndex;

							vertexBufferView[firstVertexIndex + 0].Position = { x, y, z };
							vertexBufferView[firstVertexIndex + 1].Position = { x, y, z + Z(voxelSize) };
							vertexBufferView[firstVertexIndex + 2].Position = { x, y + Y(voxelSize), z + Z(voxelSize) };
							vertexBufferView[firstVertexIndex + 3].Position = { x, y + Y(voxelSize), z };
							pointBufferView[6 * faceIndex + 0] = firstVertexIndex + 0;
							pointBufferView[6 * faceIndex + 1] = firstVertexIndex + 1;
							pointBufferView[6 * faceIndex + 2] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 3] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 4] = firstVertexIndex + 3;
							pointBufferView[6 * faceIndex + 5] = firstVertexIndex + 0;

							++faceIndex;
						}
						if (!GetIsVoxelOpaque(i + 1, j, k))
						{
							const size_t firstVertexIndex = 4 * faceIndex;

							vertexBufferView[firstVertexIndex + 0].Position = { x + X(voxelSize), y, z };
							vertexBufferView[firstVertexIndex + 1].Position = { x + X(voxelSize), y + Y(voxelSize), z };
							vertexBufferView[firstVertexIndex + 2].Position = { x + X(voxelSize), y + Y(voxelSize), z + Z(voxelSize) };
							vertexBufferView[firstVertexIndex + 3].Position = { x + X(voxelSize), y, z + Z(voxelSize) };
							pointBufferView[6 * faceIndex + 0] = firstVertexIndex + 0;
							pointBufferView[6 * faceIndex + 1] = firstVertexIndex + 1;
							pointBufferView[6 * faceIndex + 2] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 3] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 4] = firstVertexIndex + 3;
							pointBufferView[6 * faceIndex + 5] = firstVertexIndex + 0;

							++faceIndex;
						}
						if (!GetIsVoxelOpaque(i, j - 1, k))
						{
							const size_t firstVertexIndex = 4 * faceIndex;

							vertexBufferView[firstVertexIndex + 0].Position = { x, y, z };
							vertexBufferView[firstVertexIndex + 1].Position = { x + X(voxelSize), y, z };
							vertexBufferView[firstVertexIndex + 2].Position = { x + X(voxelSize), y, z + Z(voxelSize) };
							vertexBufferView[firstVertexIndex + 3].Position = { x, y, z + Z(voxelSize) };
							pointBufferView[6 * faceIndex + 0] = firstVertexIndex + 0;
							pointBufferView[6 * faceIndex + 1] = firstVertexIndex + 1;
							pointBufferView[6 * faceIndex + 2] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 3] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 4] = firstVertexIndex + 3;
							pointBufferView[6 * faceIndex + 5] = firstVertexIndex + 0;

							++faceIndex;
						}
						if (!GetIsVoxelOpaque(i, j + 1, k))
						{
							const size_t firstVertexIndex = 4 * faceIndex;

							vertexBufferView[firstVertexIndex + 0].Position = { x, y + Y(voxelSize), z };
							vertexBufferView[firstVertexIndex + 1].Position = { x, y + Y(voxelSize), z + Z(voxelSize) };
							vertexBufferView[firstVertexIndex + 2].Position = { x + X(voxelSize), y + Y(voxelSize), z + Z(voxelSize) };
							vertexBufferView[firstVertexIndex + 3].Position = { x + X(voxelSize), y + Y(voxelSize), z };
							pointBufferView[6 * faceIndex + 0] = firstVertexIndex + 0;
							pointBufferView[6 * faceIndex + 1] = firstVertexIndex + 1;
							pointBufferView[6 * faceIndex + 2] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 3] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 4] = firstVertexIndex + 3;
							pointBufferView[6 * faceIndex + 5] = firstVertexIndex + 0;

							++faceIndex;
						}
						if (!GetIsVoxelOpaque(i, j, k - 1))
						{
							const size_t firstVertexIndex = 4 * faceIndex;

							vertexBufferView[firstVertexIndex + 0].Position = { x, y, z };
							vertexBufferView[firstVertexIndex + 1].Position = { x, y + Y(voxelSize), z };
							vertexBufferView[firstVertexIndex + 2].Position = { x + X(voxelSize), y + Y(voxelSize), z };
							vertexBufferView[firstVertexIndex + 3].Position = { x + X(voxelSize), y, z };
							pointBufferView[6 * faceIndex + 0] = firstVertexIndex + 0;
							pointBufferView[6 * faceIndex + 1] = firstVertexIndex + 1;
							pointBufferView[6 * faceIndex + 2] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 3] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 4] = firstVertexIndex + 3;
							pointBufferView[6 * faceIndex + 5] = firstVertexIndex + 0;

							++faceIndex;
						}
						if (!GetIsVoxelOpaque(i, j, k + 1))
						{
							const size_t firstVertexIndex = 4 * faceIndex;

							vertexBufferView[firstVertexIndex + 0].Position = { x, y, z + Z(voxelSize) };
							vertexBufferView[firstVertexIndex + 1].Position = { x + X(voxelSize), y, z + Z(voxelSize) };
							vertexBufferView[firstVertexIndex + 2].Position = { x + X(voxelSize), y + Y(voxelSize), z + Z(voxelSize) };
							vertexBufferView[firstVertexIndex + 3].Position = { x, y + Y(voxelSize), z + Z(voxelSize) };
							pointBufferView[6 * faceIndex + 0] = firstVertexIndex + 0;
							pointBufferView[6 * faceIndex + 1] = firstVertexIndex + 1;
							pointBufferView[6 * faceIndex + 2] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 3] = firstVertexIndex + 2;
							pointBufferView[6 * faceIndex + 4] = firstVertexIndex + 3;
							pointBufferView[6 * faceIndex + 5] = firstVertexIndex + 0;

							++faceIndex;
						}
					}

					x += X(voxelSize);
				}

				y += X(voxelSize);
			}

			z += X(voxelSize);
		}

		mesh.Submeshes.emplace_back
		(
			mPalleteMaterials[submeshIndex],
			Renderer::GetInstance()->MakeTopology(TriangleList(move(pointBuffer))),
			Renderer::GetInstance()->MakeVertexBuffer(move(vertexBuffer))
		);
	}

	mMesh.Set(move(mesh));
	mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(mMesh));
	UpdateMeshScale();
}
