#include "Label.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::detail;

Label::Label() :
	Label("Unnamed Label", u8"Unicorn XR ÿΔא")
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
