#include "Session.hpp"

#include "detail/ComponentImpl.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Input;

Session &Session::GetInstance()
{
	static Session sInstance;

	return sInstance;
}

Session::Session()
{
}

Component<void> Session::GetComponentImpl(const Id &id) const
{
	return Component<void>(&(mComponents.at(id)));
}

Component<void> Session::ExportComponentImpl(Id &&id, type_index type, ComponentInfo &&info)
{
	auto result =
		mComponents.emplace
		(
			piecewise_construct,
			make_tuple(id),
			make_tuple(id, type, move(info))
		);

	if (result.second)
		return Component<void>(&(result.first->second));
	else
		throw logic_error("Component with Id already exported.");
}
