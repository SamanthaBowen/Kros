#include "Bracket.hpp"

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;

namespace
{
	constexpr Length zeroLength = Length::from_value(0);
}

Bracket::Bracket() :
	Bracket(1.0*cm, 1.0*cm, 1.0*cm, 1.0*cm)
{
}

Bracket::Bracket(Length width, Length height, Length thickness, Length depth) :
	MovableEntity("Bracket"),
	mWidth(width),
	mHeight(height),
	mThickness(thickness),
	mDepth(depth),
	mCube0(AddChildUnowned(make_unique<Cube>(mThickness, mThickness, mDepth))),
	mCubeX(AddChildUnowned(make_unique<Cube>(mWidth - mThickness, mThickness, mDepth))),
	mCubeY(AddChildUnowned(make_unique<Cube>(mThickness, mHeight - mThickness, mDepth)))
{
}

Bracket::~Bracket()
{
}

void Bracket::SetWidth(Length width)
{
	mWidth = width;
	
	mCube0->SetPosition(-mWidth/2 + mThickness/2, -mHeight/2 + mThickness/2, zeroLength);
	
	mCubeX->SetPosition(mThickness/2, -mHeight/2 + mThickness/2, zeroLength);
	mCubeX->SetWidth(mWidth - mThickness);
	
	mCubeY->SetPosition(-mWidth/2 + mThickness/2, mThickness/2, zeroLength);
}

void Bracket::SetHeight(Length height)
{
	mHeight = height;
	
	mCube0->SetPosition(-mWidth/2 + mThickness/2, -mHeight/2 + mThickness/2, zeroLength);
	
	mCubeX->SetPosition(mThickness/2, -mHeight/2 + mThickness/2, zeroLength);
	
	mCubeY->SetPosition(-mWidth/2 + mThickness/2, mThickness/2, zeroLength);
	mCubeY->SetHeight(mHeight - mThickness);
}

void Bracket::SetThickness(Length thickness)
{
	mThickness = thickness;
	
	mCube0->SetWidth(mThickness);
	mCube0->SetHeight(mThickness);
	
	mCubeX->SetHeight(mThickness);
	mCubeY->SetWidth(mThickness);
	
	mCubeX->SetPosition(mThickness/2, -mHeight/2 + mThickness/2, zeroLength);
	mCubeY->SetPosition(-mWidth/2 + mThickness/2, mThickness/2, zeroLength);
}

void Bracket::SetDepth(Length depth)
{
	mCube0->SetDepth(depth);
	mCubeX->SetDepth(depth);
	mCubeY->SetDepth(depth);
}

void Bracket::SetMaterial(const Scenes::Material &material)
{
	mCube0->SetMaterial(material);
	mCubeX->SetMaterial(material);
	mCubeY->SetMaterial(material);
}
