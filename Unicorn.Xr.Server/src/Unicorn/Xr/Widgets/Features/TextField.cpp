#include "TextField.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;

TextField::TextField() :
	TextField("Text Field")
{
}

TextField::TextField(const utf8 &name) :
	TextField(name, u8"Unicorn XR ÿΔא")
{
}

TextField::TextField(const utf8 &name, const shared_ptr<Source<utf8>> &source) :
	Label(name, source),
	mPaper(AddChild(yield_shared(new InsideOutCube())))
{
	// TODO: Use Padding to prevent TextSelection from clipping the back paper wall.

	mOgreText->SetColour(Ogre::ColourValue::Black);

	SetSize(0.5, 0.5, 0);
}

TextField::TextField(const utf8 &name, const utf8 &value) :
	TextField(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

void TextField::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	Label::HandleSizeChanged(oldSize, newSize);
	mPaper->SetSize(newSize);
}

bool TextField::IsWritable() const
{
	return TextFeature::IsWritable();
}

void TextField::UpdateAutoSizing()
{
	if (GetIsAutoSizedArea())
	{
		switch (GetTextFlow().Orientation)
		{
			case ContentOrientation::Horizontal:
				SetAutoSizing(false, true, GetIsAutoSizedDepth());
				break;
			case ContentOrientation::Vertical:
				SetAutoSizing(true, false, GetIsAutoSizedDepth());
				break;
			default:
				SetAutoSizing(false, false, GetIsAutoSizedDepth());
		}
	}
	else
		SetAutoSizing(false, false, GetIsAutoSizedDepth());
}
