#include "Panel.hpp"
#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Fencing/SquareFence.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;

Panel::Panel(const utf8 &name) :
	Container(name)
{
	SetIsAutoSizedDepth(true);
}

bool Panel::GetIsAutoSizedDepth() const
{
	return Z(GetAutoSizing());
}

void Panel::SetIsAutoSizedDepth(bool autoSizedDepth)
{
	const auto &autoSizing = GetAutoSizing();

	SetAutoSizing(X(autoSizing), Y(autoSizing), autoSizedDepth);
}

shared_ptr<Compartment> Panel::CreateCompartment(const shared_ptr<Widget> &widget) const
{
	return yield_shared(new Compartment(widget, yield_shared(new SquareFence())));
}
