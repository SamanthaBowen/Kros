#include "SimpleUiElement.hpp"

#include <Kros/XrUi/detail/Parts/WireCube.hpp>
#include <Kros/XrUi/Geometry/Box.hpp>

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;

SimpleUiElement::SimpleUiElement() :
	SimpleUiElement("Unnamed Simple UI Element")
{
}

SimpleUiElement::SimpleUiElement(const utf8 &name) :
	UiElement(name)
{
	SetSize(0, 0, 0);
}

SimpleUiElement::SimpleUiElement(utf8 &&name) :
	UiElement(move(name))
{
	SetSize(0, 0, 0);
}

SimpleUiElement::~SimpleUiElement()
{
}

vec<Length, 3> SimpleUiElement::GetSize() const
{
	return mSize;
}

void SimpleUiElement::SetSize(vec<Length, 3> size)
{
	const auto oldSize = exchange(mSize, size);

	Entity::SetGestureBoundingBox(Box(Pose(), mSize));

	if (mDebugSizeBox)
		mDebugSizeBox->SetSize(mSize);

	OnSizeChanged(oldSize, mSize);
}

void SimpleUiElement::OnSizeChanged(boost::qvm::vec<Geometry::Length, 3> oldSize, boost::qvm::vec<Geometry::Length, 3> newSize)
{
	HandleSizeChanged(oldSize, mSize);
	mSizeChanged(oldSize, newSize);
}

void SimpleUiElement::SetGestureBoundingBox(const Box &gestureBoundingBox)
{
	if (!Box(Pose(), mSize).Contains(gestureBoundingBox))
		throw invalid_argument("Custom Gesture Bounding Box must not exceed Widget size box.");
	
	Entity::SetGestureBoundingBox(gestureBoundingBox);
}

void SimpleUiElement::SetDebugSizeBoxIsVisible(bool isVisible)
{
	if (isVisible)
	{
		if (!mDebugSizeBox)
		{
			mDebugSizeBox = make_unique<WireCube>();
			// TODO: Styling debug-sizebox-material property
			mDebugSizeBox->SetMaterial(SolidColorMaterial(0.0, 1.0, 0.0));
			mDebugSizeBox->SetSize(mSize);

			AddChildUnowned(mDebugSizeBox);
		}
	}
	else
	{
		if (mDebugSizeBox)
		{
			RemoveChild(mDebugSizeBox);
			mDebugSizeBox = nullptr;
		}
	}
}
