#include "Skeleton.hpp"

#include <boost/uuid/nil_generator.hpp>
#include <Unicorn/Aux/Input/Session.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::uuids;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;

namespace
{
	template <typename T>
	Component<T> ExportSkeletonComponent(utf8 name)
	{
		ComponentInfo info;
		info.Name = name;

		return
			Session::GetInstance().ExportComponent<T>
			(
				Id(nil_uuid(), "0.Unicorn.Xr.Input.Skeleton" + name),
				move(info)
			);
	}

	template <typename T>
	VariableComponent<T> ExportSkeletonVariableComponent(utf8 name)
	{
		return ExportSkeletonComponent<shared_ptr<Variable<T>>>(name);
	}
}

namespace Unicorn::Xr::Input::Components
{
	Component<Geometry::Space> Skeleton::Site::Space =
		ExportSkeletonComponent<Geometry::Space>("Site.Space");

	VariableComponent<const quat<double>> Skeleton::Joint::Bend =
		ExportSkeletonVariableComponent<const quat<double>>("Joint.Bend");

	Component<Geometry::Space> Skeleton::Bone::Midpoint =
		ExportSkeletonComponent<Geometry::Space>("Bone.Midpoint");

	VariableComponent<const Geometry::Length> Skeleton::Bone::Length =
		ExportSkeletonVariableComponent<const Geometry::Length>("Bone.Length");

}
