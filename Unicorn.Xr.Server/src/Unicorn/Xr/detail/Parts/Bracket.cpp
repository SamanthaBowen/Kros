#include "Bracket.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;

namespace
{
	constexpr Length zeroLength = Length::from_value(0);
}

Bracket::Bracket() :
	Bracket(Material::Test)
{
}

Bracket::Bracket(Material material) :
	Bracket(material, 1.0*cm, 1.0*cm, 1.0*cm, 1.0*cm)
{
}

Bracket::Bracket(Material material, Length width, Length height, Length thickness, Length depth) :
	MovableEntity("Bracket"),
	mCubeX(AddChildUnowned(make_unique<Cube>(material, width, thickness, depth))),
	mCubeY(AddChildUnowned(make_unique<Cube>(material, thickness, height, depth)))
{
}

Bracket::~Bracket()
{
}

void Bracket::SetWidth(Length width)
{
	mCubeX->SetWidth(width);
	mCubeY->SetPosition(-width/2 + X(mCubeY->GetSize())/2, zeroLength, zeroLength);
}

void Bracket::SetHeight(Length height)
{
	mCubeY->SetHeight(height);
	mCubeX->SetPosition(zeroLength, -height/2 + Y(mCubeX->GetSize())/2, zeroLength);
}

void Bracket::SetThickness(Length thickness)
{
	mCubeX->SetHeight(thickness);
	mCubeY->SetWidth(thickness);
	
	mCubeY->SetPosition(-X(mCubeX->GetSize())/2 + thickness/2, zeroLength, zeroLength);
	mCubeX->SetPosition(zeroLength, -Y(mCubeY->GetSize())/2 + thickness/2, zeroLength);
}

void Bracket::SetDepth(Length depth)
{
	mCubeX->SetDepth(depth);
	mCubeY->SetDepth(depth);
}

void Bracket::SetMaterial(Material material)
{
	mCubeX->SetMaterial(material);
	mCubeY->SetMaterial(material);
}
