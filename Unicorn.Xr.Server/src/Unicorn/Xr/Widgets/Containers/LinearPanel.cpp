#include "LinearPanel.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

LinearPanel::LinearPanel(const utf8 &name, ContentDirection direction, ContentLinearPosition gravity) :
	LinearContainer<Panel>(name, direction, gravity)
{
}

LinearPanel::LinearPanel(ContentDirection direction, ContentLinearPosition gravity) :
	LinearPanel("Linear Panel", direction, gravity)
{
}
