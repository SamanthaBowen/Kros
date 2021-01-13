#define BOOST_BIND_NO_PLACEHOLDERS

#include "Site.hpp"

#include "Kros/XrUi/Input/Skeletons/Skeleton.hpp"

using namespace std;
using namespace Kros::Aux::Input;

using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;

Site::Site() :
	mSpaceOrigin(make_shared<SpaceOrigin>())
{
}

Space Site::GetSpace() const
{
	return mSpaceOrigin;
}

shared_ptr<SpaceOrigin> Site::GetSpaceOrigin()
{
	return mSpaceOrigin;
}
