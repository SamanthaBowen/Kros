#include "TextField.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

TextField::TextField() :
	TextField("Unnamed Text Field")
{
}

TextField::TextField(const utf8 &name) :
	TextField(name, "")
{
}

TextField::TextField(const utf8 &name, const utf8 &value) :
	TextField(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

TextField::TextField(const utf8 &name, const shared_ptr<Source<utf8>> &source) :
	BasicTextFeature(name, source),
	mPaper(AddChildUnowned(make_unique<InsideOutCube>(Material::Paper)))
{
	SetSuggestsCaret(true);

	GetOgreText()->SetColour(Ogre::ColourValue::Black);
	SetAlignment(ContentAlignment::TextStart);
}

void TextField::HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize)
{
	BasicTextFeature::HandleSizeChanged(oldSize, newSize);
	mPaper->SetSize(newSize);
}
