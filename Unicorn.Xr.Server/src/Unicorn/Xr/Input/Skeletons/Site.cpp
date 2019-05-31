#define BOOST_BIND_NO_PLACEHOLDERS

#include "Site.hpp"

#include "Unicorn/Xr/Input/Skeletons/Skeleton.hpp"

using namespace std;
using namespace Unicorn::Aux::Input;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::Skeletons;

Space Site::GetSpace() const
{
	return mSpaceOrigin->GetPermanentSpace();
}

void Site::SetCurrentSpace(Space space)
{
	mSpaceOrigin->SetCurrentSpace(space);
}
