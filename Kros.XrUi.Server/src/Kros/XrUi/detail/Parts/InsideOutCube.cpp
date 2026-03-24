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

#include "InsideOutCube.hpp"

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"
#include "Kros/XrUi/Scenes/Materials/FallbackMaterial.hpp"
#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"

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
	mHasFront(hasFront)
{
	SetMaterial(FallbackMaterial());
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

void InsideOutCube::SetMaterial(const Scenes::Material& material)
{
	mMaterial = Renderer::GetInstance()->MakeMaterial(material);

	if (mMeshInstance)
		mMeshInstance->SetMaterial(mMaterial);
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
