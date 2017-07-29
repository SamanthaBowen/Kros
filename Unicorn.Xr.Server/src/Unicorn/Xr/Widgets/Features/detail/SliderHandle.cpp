#include "SliderHandle.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Features::detail;

SliderHandle::SliderHandle() :
	mOrientation(ContentOrientation::Horizontal),
	mCube(AddChild(make_shared<Cube>()))
{
}

const vec<double, 3> &SliderHandle::GetSize()
{
	return mCube->GetSize();
}

ContentOrientation SliderHandle::GetOrientation() const
{
	return mOrientation;
}

void SliderHandle::SetFlowOrientation(ContentOrientation orientation)
{
	mOrientation = orientation;
}

void SliderHandle::HandleThemeChanged()
{
	UpdateParts();
}

void SliderHandle::UpdateParts()
{
	auto &&theme = GetTheme();
	auto thickness = theme->GetSliderHandleThickness();
	auto height = theme->GetSliderHandleHeight();
	auto depth = theme->GetSliderHandleDepth();

	switch (mOrientation)
	{
		case ContentOrientation::Horizontal:
		default:
			mCube->SetSize({thickness, height, depth});
			break;
		case ContentOrientation::Vertical:
			mCube->SetSize({height, thickness, depth});
			break;
	}
}
