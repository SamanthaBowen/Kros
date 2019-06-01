#include "FreeformSpace.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

FreeformSpace::FreeformSpace() :
	FreeformSpace("Freeform Space")
{
}

FreeformSpace::FreeformSpace(const utf8 &name) :
	FreeformContainer<SpaceContainer>(name)
{
}
