#include "WireCube.hpp"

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

WireCube::WireCube() :
	WireCube({ 1.0*m, 1.0*m, 1.0*m })
{
}

WireCube::WireCube(const Size &size) :
	MovableEntity("Wire Cube"),
	mSize(size),
	mMaterial(FallbackMaterial())
{
}

void WireCube::SetSize(const Size &size)
{
	mSize = size;

	if (mMeshInstance)
		mMeshInstance->SetScale(mSize);
}

void WireCube::SetMaterial(const Scenes::Material &material)
{
	mMaterial = material;

	if (mMeshInstance)
		mMeshInstance->SetMaterial(mMaterial);
}

void WireCube::HandleThemeChanged()
{
	auto mesh = GetTheme()->GetWireCubeMesh();

	if (mesh)
	{
		mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		mMeshInstance->SetScale(mSize);
		mMeshInstance->SetMaterial(mMaterial);
	}
}
