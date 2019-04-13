#include "Session.hpp"

#include "detail/ComponentImpl.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Input;

Component Session::GetComponentImpl(const Id &id) const
{
	return Component(&(mComponents.at(id)));
}

Component Session::ExportComponentImpl(Id &&id, type_index type, const ComponentInfo &info)
{
	auto result =
		mComponents.emplace
		(
			piecewise_construct,
			make_tuple(id),
			make_tuple(id, type, info)
		);

	if (result.second)
		return Component(&*(result.first));
}
