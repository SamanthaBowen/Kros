#include "InsideOutCube.hpp"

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

InsideOutCube::InsideOutCube(bool hasFront) :
	InsideOutCube({ 1.0*m, 1.0*m, 1.0*m }, hasFront)
{
}

InsideOutCube::InsideOutCube(const vec<Length, 3> &size, bool hasFront) :
	MovableEntity("Inside Out Cube"),
	mSize(size),
	mHasFront(hasFront),
	mMaterial(FallbackMaterial())
{
}

void InsideOutCube::SetSize(const vec<Length, 3> &size)
{
	mSize = size;

	if (mMeshInstance)
		mMeshInstance->SetScale(mSize);
}

bool InsideOutCube::GetHasFront() const
{
	return mHasFront;
}

void InsideOutCube::SetHasFront(bool hasFront)
{
	mHasFront = hasFront;
	
	auto theme = GetTheme();
	auto mesh = mHasFront ? theme->GetInsideOutCubeMesh() : theme->GetFrontlessInsideOutCubeMesh();

	if (mesh)
	{
		mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		mMeshInstance->SetScale(mSize);
		mMeshInstance->SetMaterial(mMaterial);
	}
}

void InsideOutCube::SetMaterial(const Scenes::Material &material)
{
	mMaterial = material;

	if (mMeshInstance)
		mMeshInstance->SetMaterial(material);
}

void InsideOutCube::HandleThemeChanged()
{
	auto theme = GetTheme();

	auto mesh = mHasFront ? theme->GetInsideOutCubeMesh() : theme->GetFrontlessInsideOutCubeMesh();

	if (mesh)
	{
		mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		mMeshInstance->SetScale(mSize);
		mMeshInstance->SetMaterial(mMaterial);
	}
}
