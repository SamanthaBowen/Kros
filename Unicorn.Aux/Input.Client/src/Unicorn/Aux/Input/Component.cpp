#include "Component.hpp"

#include "detail/ComponentImpl.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Input;

template <>
const Id &Component<void>::GetId() const
{
	return mImpl->Id;
}

template <>
type_index Component<void>::GetType() const
{
	return mImpl->Type;
}

template <>
const ComponentInfo &Component<void>::GetInfo() const
{
	return mImpl->Info;
}
