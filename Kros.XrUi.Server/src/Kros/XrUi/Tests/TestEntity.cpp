#include "TestEntity.hpp"

#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/detail/Parts/Cube.hpp"

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"
#include "Kros/XrUi/Scenes/Materials/FallbackMaterial.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Tests;

TestEntity::TestEntity(int extra) :
	MovableEntity("Test Entity")
{
	mCube = AddChildUnowned(make_unique<Cube>(FallbackMaterial()));

	if (extra > 0)
	{
		auto next = make_unique<TestEntity>(extra - 1);

		auto &&orientation = rotx_quat<double>( acos(-1.0)*2 * (1.0/64.0) );

		next->SetPose(Pose(0*m, 2*m, 0*m, orientation));

		AddChild(move(next));
	}
}

TestEntity::~TestEntity()
{
}
