#include "Kros/Core/Symbolic/Function.hpp"

#include "Kros/Core/Symbolic/detail/FunctionImpl.hpp"
#include "Kros/Core/Symbolic/detail/LocalFunctionImpl.hpp"

using namespace std;
using namespace Kros::Utils::Text;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;

namespace Kros
{
namespace Core
{
namespace CurrentContext
{
	RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &object);
}
}
}

Function::Function(function<SymbolicObject(SymbolicObject &&)> function) :
	mImpl(make_shared<LocalFunctionImpl>(move(function)))
{
}

SymbolicObject Function::operator()(SymbolicObject &&argument) const
{
	return (*mImpl)(move(argument));
}

utf8 Function::to_string() const
{
	return "function("s + CurrentContext::GetRemoteReference(mImpl).to_string() + ")"s;
}
