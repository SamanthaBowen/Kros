#include "BoneOverlay.hpp"

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Input::SkeletonOverlays;
using namespace Unicorn::Xr::Reference;

BoneOverlay::BoneOverlay(Bone *bone) :
	mBone(bone),
	mCube(unique_ptr<Cube>(new Cube(Material::Regular)))
{
}

BoneOverlay::~BoneOverlay()
{
}
