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

#include "WireCube.hpp"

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

WireCube::WireCube() :
	WireCube({ 1.0*m, 1.0*m, 1.0*m })
{
}

WireCube::WireCube(const Size &size) :
	MovableEntity("Wire Cube"),
	mSize(size)
{
	SetMaterial(FallbackMaterial());
}

void WireCube::SetSize(const Size &size)
{
	mSize = size;

	if (mMeshInstance)
		mMeshInstance->SetScale(mSize);
}

void WireCube::SetMaterial(const Scenes::Material& material)
{
	mMaterial = Renderer::GetInstance()->MakeMaterial(material);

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
