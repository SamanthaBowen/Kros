#include "Kros/Core/Symbolic/Function.hpp"

#include "Kros/Core/Context.hpp"
#include "Kros/Core/Symbolic/detail/FunctionImpl.hpp"
#include "Kros/Core/Symbolic/detail/LocalFunctionImpl.hpp"

using namespace std;
using namespace Kros::Utils::Text;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;

Function::Function(function<SymbolicObject(SymbolicObject &&)> function) :
	mImpl(make_shared<LocalFunctionImpl>(move(function)))
{
}

utf8 Function::to_string() const
{
	return "function("s + Context::GetCurrent()->GetDomain()->mRemoteObjects.GetReference(mImpl).to_string() + ")"s;
}

SymbolicObject Function::operator()(SymbolicObject &&argument) const
{
	return (*mImpl)(move(argument));
}
