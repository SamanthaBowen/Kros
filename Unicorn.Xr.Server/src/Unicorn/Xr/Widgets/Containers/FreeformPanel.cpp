#include "FreeformPanel.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

FreeformPanel::FreeformPanel() :
	FreeformPanel("Freeform Panel")
{
}

FreeformPanel::FreeformPanel(const utf8 &name) :
	FreeformContainer<Panel>(name)
{
}
