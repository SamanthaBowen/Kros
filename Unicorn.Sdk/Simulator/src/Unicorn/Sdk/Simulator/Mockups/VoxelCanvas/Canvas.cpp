#include "Canvas.hpp"

#include <cmath>
#include <OgreSceneNode.h>

#include <Unicorn/Xr/Reference/Metric.hpp>

#include <Unicorn/Xr/Styling/SolidColorMaterial.hpp>
#include <Unicorn/Xr/Styling/PhongMaterial.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Geometry;

using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;

using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Mockups::VoxelCanvas;

struct Canvas::GrabInfo
{
	boost::signals2::scoped_connection MovedConnection;

	inline GrabInfo(boost::signals2::connection movedConnection) :
		MovedConnection(move(movedConnection))
	{
	}
};

Canvas::Canvas() :
	Canvas({ 16, 16, 16 })
{
	auto &grid = *mGrid;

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

	SetPreferredSize(20*cm, 20*cm, 20*cm);
}

Canvas::Canvas(vec<size_t, 3> gridSize) :
	mGrid(make_shared<grid3d<size_t>>(gridSize, 0))
{
	mGridsNode = GetSceneNode()->createChildSceneNode();

	const auto size = GetSize();
	mGridsNode->setScale
	(
		X(size)/si::meters,
		Y(size)/si::meters,
		Z(size)/si::meters
	);

	AddPallete(SolidColorMaterial(0.0, 0.0, 0.0));
	AddPallete(SolidColorMaterial(1.0, 0.0, 0.0));
	AddPallete(SolidColorMaterial(0.0, 1.0, 0.0));
	AddPallete(SolidColorMaterial(0.0, 0.0, 1.0));

	AddPallete(SolidColorMaterial(1.0, 1.0, 1.0));
	AddPallete(SolidColorMaterial(1.0, 1.0, 0.0));
	AddPallete(SolidColorMaterial(1.0, 0.0, 1.0));
	AddPallete(SolidColorMaterial(0.0, 1.0, 1.0));

	AddPallete
	(
		PhongMaterial
		(
			Color(0.0, 0.0, 0.0),		// Emissive
			Color(0.125, 0.125, 0.125),	// Ambient
			Color(0.125, 0.125, 0.125),	// Diffuse
			Color(1.0, 1.0, 1.0),		// Specular
			1.0							// Shininess
		)
	);

	AddPallete
	(
		PhongMaterial
		(
			Color(0.0, 0.0, 0.0),		// Emissive
			Color(0.5, 0.125, 0.125),	// Ambient
			Color(1.0, 0.125, 0.125),	// Diffuse
			Color(1.0, 1.0, 1.0),		// Specular
			1.0							// Shininess
		)
	);

	AddPallete
	(
		PhongMaterial
		(
			Color(0.0, 0.0, 0.0),		// Emissive
			Color(0.125, 0.5, 0.125),	// Ambient
			Color(0.125, 1.0, 0.125),	// Diffuse
			Color(1.0, 1.0, 1.0),		// Specular
			1.0							// Shininess
		)
	);

	AddPallete
	(
		PhongMaterial
		(
			Color(0.0, 0.0, 0.0),		// Emissive
			Color(0.125, 0.125, 0.5),	// Ambient
			Color(0.125, 0.125, 1.0),	// Diffuse
			Color(1.0, 1.0, 1.0),		// Specular
			1.0							// Shininess
		)
	);
}

Canvas::~Canvas()
{
}

size_t Canvas::AddPallete(poly_any<Material> material)
{
	const auto index = mPalleteMaterials.size();
	mPalleteMaterials.push_back(move(material));

	const auto grid = new VoxelGrid(mGrid, index + 1);
	grid->SetMaterial(mPalleteMaterials[index]->GetOgreMaterial());
	mGridsNode->attachObject(grid);

	mGrids.push_back(grid);

	return index + 1;
}

bool Canvas::GetGrabTargetable() const
{
	return true;
}

void Canvas::HandleSizeChanged(const vec<Length, 3> &oldSize, const vec<Length, 3> &newSize)
{
	mGridsNode->setScale
	(
		X(newSize)/si::meters,
		Y(newSize)/si::meters,
		Z(newSize)/si::meters
	);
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
		grid.at(index) = 9;
}
