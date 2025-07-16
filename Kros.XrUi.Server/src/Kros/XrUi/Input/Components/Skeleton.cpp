#include "Skeleton.hpp"

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Aux/Input/Session.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::uuids;
using namespace Kros::Core;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;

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
				Id(nil_uuid(), "0.Kros.XrUi.Input.Skeleton" + name),
				move(info)
			);
	}

	template <typename T>
	VariableComponent<T> ExportSkeletonVariableComponent(utf8 name)
	{
		return ExportSkeletonComponent<shared_ptr<Variable<T>>>(name);
	}
}

namespace Kros::XrUi::Input::Components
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
