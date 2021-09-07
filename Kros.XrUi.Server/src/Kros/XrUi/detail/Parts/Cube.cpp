#include "Cube.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Reference/Metric.hpp"
#include "Kros/XrUi/Scenes/Materials/FallbackMaterial.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;

Cube::Cube(bool hasFront) :
	Cube({ 1.0*m, 1.0*m, 1.0*m }, hasFront)
{
}

Cube::Cube(vec<Length, 3> size, bool hasFront) :
	Cube(hasFront, size, FallbackMaterial())
{
}

Cube::Cube(Size size, const Scenes::Material &material) :
	Cube(true, size, material)
{
}

Cube::Cube(bool hasFront, const Size &size, const Scenes::Material &material) :
	MovableEntity("Cube"),
	mHasFront(hasFront),
	mSize(size),
	mMaterial(material)
{
}

void Cube::SetSize(const vec<Length, 3> &size)
{
	mSize = size;

	if (mMeshInstance)
		mMeshInstance->SetScale(mSize);
}

bool Cube::GetHasFront() const
{
	return mHasFront;
}

void Cube::SetHasFront(bool hasFront)
{
	mHasFront = hasFront;
	
	auto theme = GetTheme();
	auto mesh = mHasFront ? theme->GetCubeMesh() : theme->GetFrontlessCubeMesh();

	if (mesh)
	{
		mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		mMeshInstance->SetScale(mSize);
		mMeshInstance->SetMaterial(mMaterial);
	}
}

void Cube::SetMaterial(const Scenes::Material &material)
{
	mMaterial = material;

	if (mMeshInstance)
		mMeshInstance->SetMaterial(mMaterial);
}

void Cube::HandleThemeChanged()
{
	auto theme = GetTheme();

	auto mesh = mHasFront ? theme->GetCubeMesh() : theme->GetFrontlessCubeMesh();

	if (mesh)
	{
		mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		mMeshInstance->SetScale(mSize);
		mMeshInstance->SetMaterial(mMaterial);
	}
}
