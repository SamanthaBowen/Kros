#include "FreeformSpaceContainer.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

FreeformSpaceContainer::FreeformSpaceContainer() :
		FreeformSpaceContainer("Freeform Space Container")
{
}

FreeformSpaceContainer::FreeformSpaceContainer(const utf8 &name) :
	FreeformContainer<SpaceContainer>(name)
{
}
