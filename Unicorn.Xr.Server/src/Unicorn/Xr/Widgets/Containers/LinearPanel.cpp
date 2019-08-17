#include "LinearPanel.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

LinearPanel::LinearPanel(const utf8 &name, Layout::Direction direction, Layout::LinearAlignment gravity) :
	LinearContainer<Panel>(name, direction, gravity)
{
}

LinearPanel::LinearPanel(Layout::Direction direction, Layout::LinearAlignment gravity) :
	LinearPanel("Linear Panel", direction, gravity)
{
}
