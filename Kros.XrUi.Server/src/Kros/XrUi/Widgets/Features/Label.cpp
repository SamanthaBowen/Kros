#include "Label.hpp"

using namespace std;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::XrUi::Widgets::Features::detail;

Label::Label() :
	Label("Unnamed Label", u8"Kros XR UI ÿΔא")
{
}

Label::Label(const utf8 &name) :
	Label(name, name)
{
}

Label::Label(const utf8 &name, const utf8 &value) :
	Label(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

Label::Label(const utf8 &name, const utf32 &value) :
	Label(name, utf8(value))
{
}

Label::Label(const utf8 &name, shared_ptr<Source<utf8>> source) :
	BasicTextFeature(name, move(source))
{
}

Label::Label(shared_ptr<Source<utf8>> source) :
	Label("Unnamed Label", move(source))
{
}

bool Label::IsWritable() const
{
	return false;
}
